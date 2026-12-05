#pragma once

#include <winsock2.h>

#include <atomic>
#include <thread>
#include "Helpers.h"
#include "IAsamCmpReceiver.h"
#include "VecPacketEncoder.h"

class AsamCmpClient
{
public:
   AsamCmpClient(const AsamCmpClient& other) = delete;

   AsamCmpClient(AsamCmpClient&& other) noexcept = delete;

   AsamCmpClient& operator=(AsamCmpClient other) = delete;

   AsamCmpClient& operator=(AsamCmpClient&& other) noexcept = delete;

   explicit AsamCmpClient(
      std::string serverIpAddr,
      u_short serverPort,
      IAsamCmpReceiver* asamCmpReceiver);

   ~AsamCmpClient();

   void Start();

   void Stop();

private:
   std::atomic_bool forceStop_ = false;
   std::string serverIpAddr_;
   u_short serverPort_;
   std::unique_ptr<std::thread> clientThr_;
   VecPacketEncoder packetEncoder_{};
   IAsamCmpReceiver* asamCmpReceiver_;

   void ClientJob() const;
};
