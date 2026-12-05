#include "pch.h"
#include "AsamCmpServer.h"

#include <algorithm>
#include <mutex>
#include <thread>
#include <array>
#include <random>

#include "Helpers.h"

using namespace ASAM::CMP;
using namespace asamNetworking;

AsamCmpServer::AsamCmpServer(const u_short serverPort, IAsamCmpSender* asamCmpSender)
   : serverPort_(serverPort),
     asamCmpSender_(asamCmpSender)
{
   WSADATA wsaData;
   WSAStartup(MAKEWORD(2, 2), &wsaData);

   forceStop_.store(false);
   serverSocket_ = socket(AF_INET, SOCK_STREAM, 0);
   sockaddr_in address{};
   address.sin_family = AF_INET;
   address.sin_addr.s_addr = INADDR_ANY;
   address.sin_port = htons(serverPort_);
   if (const int bindRes = bind(serverSocket_, reinterpret_cast<sockaddr*>(&address), sizeof(address));
      bindRes == SOCKET_ERROR)
   {
      const int lastError = WSAGetLastError();
      const std::string errorMsg =
         "Failed to bind server socket on port " + std::to_string(serverPort_) + ". Error code: " + std::to_string(lastError);
      Report(errorMsg, report::ReportKind::nenError);
      closesocket(serverSocket_);
      WSACleanup();
      return;
   }

   // Create fixed thread pool
   threadPoolSize_ = static_cast<int>(std::thread::hardware_concurrency());
   if (threadPoolSize_ == 0)
   {
      threadPoolSize_ = defaultThrPoolSize_;
   }

   listen(serverSocket_, defaultBackLogNum_);
}

AsamCmpServer::~AsamCmpServer()
{
   closesocket(serverSocket_);
   WSACleanup();
   delete asamCmpSender_;
}

void AsamCmpServer::Start()
{
   forceStop_.store(false);
   workers_ = std::make_unique<std::vector<std::unique_ptr<std::thread>>>();
   workers_->reserve(threadPoolSize_);
   for (int i = 0; i < threadPoolSize_; i++)
   {
      workers_->emplace_back(std::make_unique<std::thread>(&AsamCmpServer::HandleRequest, this));
   }

   const std::string infoMsg = "AsamCmp server (Thread pool based) listening on port " + std::to_string(serverPort_);
   Report(infoMsg, report::ReportKind::nenError);
   serverThr_ = std::make_unique<std::thread>(&AsamCmpServer::AcceptRequest, this, serverSocket_);
}

void AsamCmpServer::Stop()
{
   forceStop_.store(true);

#if _DEBUG
   std::this_thread::sleep_for(std::chrono::seconds(1));
#endif

   // Thread pool's jobs joining can be hung, so we're detaching them
   for (int i = 0; i < threadPoolSize_; i++)
   {
      if (const auto workerThr = &workers_->at(i);
         workerThr != nullptr)
      {
         // Manually release from ownership
         auto worker = workerThr->release();
         worker->detach();
         delete worker;
         worker = nullptr;
      }
   }

   if (serverThr_ != nullptr)
   {
      serverThr_->detach();

      // Manually release from ownership
      auto workers = workers_.release();
      workers->clear();
      delete workers;
      workers = nullptr;
      auto acceptorThr = serverThr_.release();
      delete acceptorThr;
      acceptorThr = nullptr;
   }
}

Packet AsamCmpServer::GetRndPacket()
{
   // PERF: Seed for distribution can be computed in the ctor once
   std::random_device seeder;
   std::mt19937 engine{seeder()};

   constexpr int low{1};
   constexpr int high{3};
   std::uniform_int_distribution distribution{low, high};

   Packet packet;
   switch (distribution(engine))
   {
      case 1:
         packet = CreateCanPacket();
         break;
      case 2:
         packet = CreateEthernetPacket();
         break;
      case 3:
         packet = CreateLinPacket();
         break;
      default:
         packet = CreateCanPacket();
         break;
   }

   return packet;
}

void AsamCmpServer::HandleRequest()
{
   while (!forceStop_.load())
   {
      SOCKET clientSocket;
      {
         std::unique_lock lock(clientQGuard_);
         emptyQCond_.wait(lock,
                          [this]
                          {
                             return !clientQueue_.empty();
                          });
         clientSocket = clientQueue_.front();
         clientQueue_.pop();
      }

      int recvRes;
      do
      {
         // Receive data from client
         char buffer[BufLen]{};
         recvRes = recv(clientSocket, buffer, sizeof(buffer), 0);
         if (recvRes > 0)
         {
            buffer[recvRes] = '\0';
            std::string incoming{buffer};
            int cmpRes = incoming.compare(AsamClientSuId);

            // OK, the client is valid
            if (cmpRes == 0)
            {
               Packet packet = GetRndPacket();
               auto encodedPacket = packetEncoder_.Encode(packet);

               std::array<char, TotalPacketSize> encodedData;
               std::transform(
                  encodedPacket.begin(),
                  encodedPacket.end(),
                  encodedData.begin(),
                  [](const uint8_t rawByte)
                  {
                     return static_cast<char>(rawByte);
                  });

               // Send response to client
               const int sendRes = send(clientSocket, encodedData.data(), encodedData.size(), 0);
               if (sendRes == SOCKET_ERROR)
               {
                  const int lastError = WSAGetLastError();
                  const std::string errorMsg = "Failed to send from client '"
                                               + std::to_string(clientSocket)
                                               + "'. Error code: "
                                               + std::to_string(lastError);
                  Report(errorMsg, report::ReportKind::nenError);
                  break;
               }

               asamCmpSender_->OnPacketTx(packet);
#if _DEBUG
               std::this_thread::sleep_for(std::chrono::seconds(1));
#endif
            }
            else
            {
               break;
            }
         }
         else if (recvRes == 0)
         {
            // Disconnected
            const std::string disconnectMsg = "Client '" + std::to_string(clientSocket) + "' disconnected";
            Report(disconnectMsg, report::ReportKind::nenWarning);
         }
         else
         {
            // Networking error occured
            const int errorCode = WSAGetLastError();
            constexpr int bufLen = 256;
            char msgBuf[bufLen];
            msgBuf[0] = '\0';
            FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                          nullptr,
                          errorCode,
                          MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                          msgBuf,
                          sizeof(msgBuf),
                          nullptr);
            const std::string warnMsg = "Receiving failed with error: " + std::string(msgBuf) + " ";
            Report(warnMsg, report::ReportKind::nenWarning);
         }
      } while (!forceStop_.load() && recvRes > 0);

      closesocket(clientSocket);
   }
}

void AsamCmpServer::AcceptRequest(const SOCKET serverSock)
{
   while (!forceStop_.load())
   {
      {
         SOCKET clientSocket = accept(serverSock, nullptr, nullptr);
         std::scoped_lock lock(clientQGuard_);
         clientQueue_.push(clientSocket);
      }

      emptyQCond_.notify_one();
   }
}
