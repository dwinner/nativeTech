#include "pch.h"
#include "AsamCmpClient.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <algorithm>

AsamCmpClient::AsamCmpClient(std::string serverIpAddr,
                             const u_short serverPort,
                             IAsamCmpReceiver* asamCmpReceiver)
   : serverIpAddr_(std::move(serverIpAddr))
     , serverPort_(serverPort)
     , asamCmpReceiver_(asamCmpReceiver)
{
   WSADATA wsaData;
   WSAStartup(MAKEWORD(2, 2), &wsaData);
}

AsamCmpClient::~AsamCmpClient()
{
   WSACleanup();
   delete asamCmpReceiver_;
}

void AsamCmpClient::Start()
{
   clientThr_ = std::make_unique<std::thread>(&AsamCmpClient::ClientJob, this);
}

void AsamCmpClient::Stop()
{
   forceStop_.store(true);

#if _DEBUG
   std::this_thread::sleep_for(std::chrono::seconds(1));
#endif

   if (clientThr_ != nullptr && clientThr_->joinable())
   {
      clientThr_->join();

      // Manually release from ownership
      auto rawThrPtr = clientThr_.release();
      delete rawThrPtr;
      rawThrPtr = nullptr;
   }
}

void AsamCmpClient::ClientJob() const
{
   using namespace asamNetworking;
   using namespace ASAM::CMP;

   const SOCKET clientSock = socket(AF_INET, SOCK_STREAM, 0);
   if (clientSock == INVALID_SOCKET)
   {
      Report("Failed to create socket. Error code: " + std::to_string(WSAGetLastError()), report::nenError);
      return;
   }

   sockaddr_in server{};
   server.sin_family = AF_INET;
   server.sin_port = htons(serverPort_);
   inet_pton(AF_INET, serverIpAddr_.c_str(), &server.sin_addr);

   if (const auto connRes = connect(clientSock, reinterpret_cast<sockaddr*>(&server), sizeof(server));
      connRes == SOCKET_ERROR)
   {
      Report(
         "Failed to connect to server " + serverIpAddr_ + ":" + std::to_string(serverPort_) + ". Error code: " +
         std::to_string(WSAGetLastError()),
         report::nenError);
      closesocket(clientSock);
      WSACleanup();
      return;
   }

   int sendRes;
   int recvRes;
   do
   {
      const auto sUId = std::string(AsamClientSuId);
      const size_t len = sUId.length();
      sendRes = send(clientSock, sUId.c_str(), static_cast<int>(len), 0);
      char buffer[BufLen]{};
      recvRes = recv(clientSock, buffer, sizeof(buffer), 0);

      // Decode a packet
      std::vector<uint8_t> encodedPayload;
      encodedPayload.reserve(TotalPacketSize);
      std::transform(
         buffer,
         buffer + TotalPacketSize,
         encodedPayload.begin(),
         [](const char rawChar)
         {
            return static_cast<uint8_t>(rawChar);
         });

      Packet packet = packetEncoder_.Decode(encodedPayload);
      asamCmpReceiver_->OnPacketRx(packet);

#if _DEBUG
      std::this_thread::sleep_for(std::chrono::seconds(1));
#endif
   } while (sendRes != SOCKET_ERROR && recvRes > 0 && !forceStop_.load());

   closesocket(clientSock);
}
