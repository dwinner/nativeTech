#include <functional>
#include <iostream>
#include "Helpers.h"
#include "StackMemPacketEncoder.h"
#include "benchmark.h"
#include "VecPacketEncoder.h"
#include "utils.h"

using namespace std::chrono;
using namespace ASAM::CMP;
using namespace asamNetworking;

int main()
{
   constexpr int iterationNum = 1'000;
   const VecPacketEncoder vecPacketEncoder{};
   const StackMemPacketEncoder arrPacketEncoder{};
   const Packet packet = CreateCanPacket();

   // Encode (Vector based)
   const std::function<size_t()> encodeVecFn = [&]
   {
      const std::vector<uint8_t> vecBytes = vecPacketEncoder.Encode(packet);
      return vecBytes.size();
   };
   const auto vecEncodeNanos = AverageNanos(encodeVecFn, iterationNum);
   std::cout << "Encode (Vector based): " << vecEncodeNanos << " Nanoseconds" << '\n';

   // Decode (Vector based)
   const std::vector<uint8_t> bytes = vecPacketEncoder.Encode(packet);
   const std::function<size_t()> decodeVecFn = [&]
   {
      Packet decodedByVec = vecPacketEncoder.Decode(bytes);
      return decodedByVec.getPayload().getLength();
   };
   const auto vecDecodeNanos = AverageNanos(decodeVecFn, iterationNum);
   std::cout << "Decode (Vector based): " << vecDecodeNanos << " Nanoseconds" << '\n';

   // Encode (Array based)
   const std::function<size_t()> encodeArrFn = [&]
   {
      const auto arrBytes = arrPacketEncoder.Encode(packet);
      return arrBytes.size();
   };
   const auto arrEncodedNanos = AverageNanos(encodeArrFn, iterationNum);
   std::cout << "Encode (Array based): " << arrEncodedNanos << " Nanoseconds" << '\n';

   // Decode (Array based)
   const auto arrBytes = arrPacketEncoder.Encode(packet);
   const std::function<size_t()> decodeArrFn = [&]
   {
      Packet decodedByArr = arrPacketEncoder.Decode(arrBytes);
      return decodedByArr.getPayload().getLength();
   };
   const auto arrDecodedNanos = AverageNanos(decodeArrFn, iterationNum);
   std::cout << "Decode (Array based): " << arrDecodedNanos << " Nanoseconds" << '\n';
}
