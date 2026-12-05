#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <iostream>
#include <chrono>
#include "can_payload.h"
#include "encoder.h"
#include "ReportKind.h"
#include "ethernet_payload.h"
#include "lin_payload.h"

namespace asamNetworking
{
   inline static char EndOfProtocolMarker = '\n';
   inline static constexpr auto AsamClientSuId = "asam-cmp-v1.0";
   constexpr size_t BufLen = 1024;
   static constexpr uint8_t MaxPayloadDataSize = 64;
   static constexpr size_t VersionLen = sizeof(uint8_t);
   static constexpr size_t DeviceIdLen = sizeof(uint16_t);
   static constexpr size_t StreamIdLen = sizeof(uint8_t);
   static constexpr size_t SequenceCounterLen = sizeof(uint16_t);
   static constexpr size_t TimestampLen = sizeof(uint64_t);
   static constexpr size_t InterfaceIdLen = sizeof(uint32_t);
   static constexpr size_t VendorIdLen = sizeof(uint16_t);
   static constexpr size_t CommonFlagsLen = sizeof(uint8_t);
   static constexpr size_t SegmentTypeLen = sizeof(ASAM::CMP::MessageHeader::SegmentType);
   static constexpr size_t PayloadTypeLen = sizeof(uint32_t);
   static constexpr size_t PayloadSizeLen = sizeof(size_t);
   static constexpr size_t PayloadDataLen = sizeof(uint8_t) * MaxPayloadDataSize;
   constexpr size_t TotalPacketSize = VersionLen // version
                                      + DeviceIdLen // device id
                                      + StreamIdLen // stream id
                                      + SequenceCounterLen // sequence counter
                                      + TimestampLen // timestamp
                                      + InterfaceIdLen // interface id
                                      + VendorIdLen // vendor id
                                      + CommonFlagsLen // common flags
                                      + SegmentTypeLen // segment type
                                      + PayloadTypeLen // payload type
                                      + PayloadSizeLen // payload size
                                      + PayloadDataLen // max payload data size
   ;

   void Report(const std::string& aReportMessage, report::ReportKind aReportKind);

   uint64_t GetCurrentTimestamp();

   ASAM::CMP::Packet CreatePacket(uint16_t deviceId, uint32_t interfaceId, uint8_t streamId);

   ASAM::CMP::EthernetPayload CreateEthernetPayload();

   ASAM::CMP::CanPayload CreateCanPayload();

   ASAM::CMP::LinPayload CreateLinPayload();

   ASAM::CMP::Packet CreateCanPacket();

   ASAM::CMP::Packet CreateEthernetPacket();

   ASAM::CMP::Packet CreateLinPacket();

   template <typename Header>
   std::vector<uint8_t> CreateMessage(Header&& header, const std::vector<uint8_t>& data)
   {
      const size_t messageSize = sizeof(header) + data.size();
      std::vector<uint8_t> message(messageSize);
      memcpy(message.data(), &header, sizeof(header));
      std::copy(data.begin(), data.end(), std::next(message.begin(), sizeof(header)));

      return message;
   }

   std::vector<uint8_t> CreateCanDataMessage(const uint32_t arbId, const std::vector<uint8_t>& data);

   std::vector<uint8_t> CreateLinDataMessage(const uint8_t linId, const std::vector<uint8_t>& data);

   std::vector<uint8_t> CreateEthernetDataMessage(const std::vector<uint8_t>& data);
}
