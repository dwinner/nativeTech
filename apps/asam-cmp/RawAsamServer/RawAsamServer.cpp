#include <winsock2.h>

#include <iostream>
#include <thread>
#include <chrono>
#include <fstream>
#include "packet.h"
#include "AsamCmpServer.h"
#include "DefaultAsamCmpSender.h"
#include "Helpers.h"

#pragma comment(lib, "ws2_32.lib")

namespace
{
   constexpr u_short DefaultPort = 3333;
   std::unique_ptr<AsamCmpServer> ServerImpl;
}

int main()
{
   using namespace asamNetworking;
   using namespace ASAM::CMP;

   ServerImpl = std::make_unique<AsamCmpServer>(
      DefaultPort,
      new DefaultAsamCmpSender());
   ServerImpl->Start();

#if _DEBUG
   std::cout << "Press enter to quit" << "\n";
   std::cin.get();
   std::this_thread::sleep_for(std::chrono::seconds(1));
#endif

   ServerImpl->Stop();
   const auto server = ServerImpl.release();
   delete server;
   ServerImpl = nullptr;

   return 0;
}
