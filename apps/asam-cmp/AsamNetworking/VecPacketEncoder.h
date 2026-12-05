#pragma once

#include "packet.h"
#include <cstdint>
#include <vector>
#include <iostream>
#include <numeric>

// PERF: Had better use std::array to improve performance

/**
 * Vector based serializer for encoding/decoding packet, the generic payload
 */
class VecPacketEncoder
{
public:
   [[nodiscard]] std::vector<uint8_t> Encode(const ASAM::CMP::Packet& aPacket) const;

   [[nodiscard]] ASAM::CMP::Packet Decode(const std::vector<uint8_t>& aRawPayload) const;

   ~VecPacketEncoder() = default;

private:
   bool isBigEndian_ = IsBigEndian();

   static bool IsBigEndian()
   {
      constexpr union
      {
         uint32_t uintField;
         char charField[4];
      } dual = {0x01020304};

      return dual.charField[0] == 1;
   }

   template <typename T>
   [[nodiscard]] std::vector<uint8_t> ToBytes(T value) const
   {
      std::vector<uint8_t> buffer(sizeof(T));
      std::copy_n(reinterpret_cast<uint8_t*>(&value), sizeof(T), buffer.begin());
      if (!isBigEndian_)
      {
         std::reverse(buffer.begin(), buffer.end());
      }

      return buffer;
   }

   template <typename T>
   [[nodiscard]] T FromBytes(std::vector<uint8_t> bytes) const
   {
      if (!isBigEndian_)
      {
         std::reverse(bytes.begin(), bytes.end());
      }

      T* buffer = reinterpret_cast<T*>(bytes.data());

      return *buffer;
   }
};
