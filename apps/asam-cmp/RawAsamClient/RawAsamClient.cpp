#include <winsock2.h>

#include <iostream>
#include <thread>

#include "AsamCmpClient.h"
#include "DefaultAsamCmpReceiver.h"

#pragma comment(lib, "ws2_32.lib")

namespace
{
   std::unique_ptr<AsamCmpClient> ClientImpl;

   constexpr u_short DefaultPort = 3333;
   char DefaultAddr[] = "127.0.0.1";
}

int main()
{
   ClientImpl = std::make_unique<AsamCmpClient>(std::string(DefaultAddr),
                                                DefaultPort,
                                                new DefaultAsamCmpReceiver());
   ClientImpl->Start();

   std::cout << "Press enter to quit" << "\n";
   std::cin.get();

   ClientImpl->Stop();
   const auto client = ClientImpl.release();
   delete client;
   ClientImpl = nullptr;

   return 0;
}
