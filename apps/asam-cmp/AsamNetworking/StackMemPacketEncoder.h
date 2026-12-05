#pragma once

#include <array>
#include <cstdint>
#include <algorithm>
#include "Helpers.h"
#include "packet.h"

class StackMemPacketEncoder
{
public:
   [[nodiscard]] std::array<uint8_t, asamNetworking::TotalPacketSize> Encode(const ASAM::CMP::Packet& aPacket) const;

   [[nodiscard]] ASAM::CMP::Packet Decode(const std::array<uint8_t, asamNetworking::TotalPacketSize>& aRawPayload) const;

   ~StackMemPacketEncoder() = default;

private:
   template <typename T>
   [[nodiscard]] std::array<uint8_t, sizeof(T)> ToBytes(T value) const
   {
      std::array<uint8_t, sizeof(T)> buffer;
      std::copy_n(reinterpret_cast<uint8_t*>(&value), sizeof(T), buffer.begin());
      return buffer;
   }

   template <typename T>
   [[nodiscard]] T FromBytes(std::array<uint8_t, sizeof(T)> bytes) const
   {
      T* buffer = reinterpret_cast<T*>(bytes.data());
      return *buffer;
   }

   template <typename T, std::size_t... TSize>
   [[nodiscard]] auto Concatenate(const std::array<T, TSize>&... arrays) const
   {
      std::array<T, (TSize + ...)> result;
      std::size_t index{};
      ((std::copy_n(arrays.begin(), TSize, result.begin() + index), index += TSize), ...);
      return result;
   }
};
