#include "pch.h"
#include "Helpers.h"
#include "packet.h"
#include <numeric>

#include "ethernet_payload.h"

namespace asamNetworking
{
   using namespace ASAM::CMP;

   void Report(const std::string& aReportMessage, const report::ReportKind aReportKind)
   {
      std::cout << aReportMessage << std::to_string(aReportKind) << '\n';
   }

   uint64_t GetCurrentTimestamp()
   {
      return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
   }

   Packet CreatePacket(const uint16_t deviceId, const uint32_t interfaceId, const uint8_t streamId)
   {
      Packet packet{};
      packet.setDeviceId(deviceId);
      packet.setInterfaceId(interfaceId);
      packet.setStreamId(streamId);
      packet.setTimestamp(GetCurrentTimestamp());

      return packet;
   }

   EthernetPayload CreateEthernetPayload()
   {
      static constexpr size_t dataSize = 40;
      std::vector<uint8_t> data;
      data.resize(dataSize);
      std::iota(data.begin(), data.end(), uint8_t{});
      std::vector<uint8_t> message = CreateEthernetDataMessage(data);
      EthernetPayload payload{message.data(), message.size()};

      return payload;
   }

   CanPayload CreateCanPayload()
   {
      constexpr uint32_t arbId = 14;

      std::vector<uint8_t> canData(8);
      std::iota(canData.begin(), canData.end(), uint8_t{});
      CanPayload canPayload;
      canPayload.setId(arbId);
      canPayload.setData(canData.data(), static_cast<uint8_t>(canData.size()));

      return canPayload;
   }

   LinPayload CreateLinPayload()
   {
      constexpr uint8_t linId = 33;
      constexpr size_t dataSize = 40;
      std::vector<uint8_t> data;
      data.resize(dataSize);
      std::iota(data.begin(), data.end(), uint8_t{});
      std::vector<uint8_t> message = CreateLinDataMessage(linId, data);
      LinPayload linPayload{message.data(), message.size()};

      return linPayload;
   }

   Packet CreateCanPacket()
   {
      constexpr uint16_t deviceId = 10;
      constexpr uint32_t interfaceId = 20;
      constexpr uint8_t streamId = 30;

      auto packet = CreatePacket(deviceId, interfaceId, streamId);
      const auto canPayload = CreateCanPayload();
      packet.setPayload(canPayload);

      return packet;
   }

   Packet CreateLinPacket()
   {
      constexpr uint16_t deviceId = 10;
      constexpr uint32_t interfaceId = 20;
      constexpr uint8_t streamId = 30;

      auto packet = CreatePacket(deviceId, interfaceId, streamId);
      const auto linPayload = CreateLinPayload();
      packet.setPayload(linPayload);

      return packet;
   }

   Packet CreateEthernetPacket()
   {
      constexpr uint16_t deviceId = 10;
      constexpr uint32_t interfaceId = 20;
      constexpr uint8_t streamId = 30;

      auto packet = CreatePacket(deviceId, interfaceId, streamId);
      const auto ethernetPayload = CreateEthernetPayload();
      packet.setPayload(ethernetPayload);

      return packet;
   }

   std::vector<uint8_t> CreateCanDataMessage(const uint32_t arbId, const std::vector<uint8_t>& data)
   {
      CanPayload::Header header;
      header.setId(arbId);
      header.setDataLength(static_cast<uint8_t>(data.size()));
      constexpr uint8_t dlc = 0x0F;
      header.setDlc(dlc);

      return CreateMessage(header, data);
   }

   std::vector<uint8_t> CreateLinDataMessage(const uint8_t linId, const std::vector<uint8_t>& data)
   {
      LinPayload::Header header;
      header.setLinId(linId);
      header.setDataLength(static_cast<uint8_t>(data.size()));

      return CreateMessage(header, data);
   }

   std::vector<uint8_t> CreateEthernetDataMessage(const std::vector<uint8_t>& data)
   {
      EthernetPayload::Header header;
      header.setDataLength(static_cast<uint16_t>(data.size()));

      return CreateMessage(header, data);
   }
}
