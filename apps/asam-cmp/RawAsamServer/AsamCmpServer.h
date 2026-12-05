#pragma once

#include <mutex>
#include <queue>
#include <thread>
#include <winsock2.h>
#include "IAsamCmpSender.h"
#include "VecPacketEncoder.h"

class AsamCmpServer
{
public:
   AsamCmpServer(const AsamCmpServer& other) = delete;

   AsamCmpServer(AsamCmpServer&& other) noexcept = delete;

   AsamCmpServer& operator=(AsamCmpServer other) = delete;

   AsamCmpServer& operator=(AsamCmpServer&& other) noexcept = delete;

   explicit AsamCmpServer(u_short serverPort, IAsamCmpSender* sender);

   ~AsamCmpServer();

   void Start();

   void Stop();

private:
   std::atomic_bool forceStop_ = false;
   u_short serverPort_;
   SOCKET serverSocket_;
   int threadPoolSize_;
   std::unique_ptr<std::vector<std::unique_ptr<std::thread>>> workers_;
   std::unique_ptr<std::thread> serverThr_;
   std::mutex clientQGuard_;
   std::condition_variable emptyQCond_;
   std::queue<SOCKET> clientQueue_;
   VecPacketEncoder packetEncoder_;
   IAsamCmpSender* asamCmpSender_;

   const int defaultThrPoolSize_ = 2;
   const int32_t defaultBackLogNum_ = 10;

   static ASAM::CMP::Packet GetRndPacket();

   void HandleRequest();

   void AcceptRequest(SOCKET serverSock);
};
