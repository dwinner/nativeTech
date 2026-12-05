#include "pch.h"
#include "StackMemPacketEncoder.h"

#include <cassert>

using namespace ASAM::CMP;
using namespace asamNetworking;

std::array<uint8_t, TotalPacketSize> StackMemPacketEncoder::Encode(const Packet& aPacket) const
{
   // Get items by value from packet
   const uint8_t version = aPacket.getVersion();
   const std::array<uint8_t, VersionLen> packedVersion = ToBytes(version);

   const uint16_t deviceId = aPacket.getDeviceId();
   const std::array<uint8_t, DeviceIdLen> packedDeviceId = ToBytes(deviceId);

   const uint8_t streamId = aPacket.getStreamId();
   const std::array<uint8_t, StreamIdLen> packedStreamId = ToBytes(streamId);

   const uint16_t sequenceCounter = aPacket.getSequenceCounter();
   const std::array<uint8_t, SequenceCounterLen> packedSequenceCounter = ToBytes(sequenceCounter);

   const uint64_t timestamp = aPacket.getTimestamp();
   const std::array<uint8_t, TimestampLen> packedTimestamp = ToBytes(timestamp);

   const uint32_t interfaceId = aPacket.getInterfaceId();
   const std::array<uint8_t, InterfaceIdLen> packedInterfaceId = ToBytes(interfaceId);

   const uint16_t vendorId = aPacket.getVendorId();
   const std::array<uint8_t, VendorIdLen> packedVendorId = ToBytes(vendorId);

   const uint8_t commonFlags = aPacket.getCommonFlags();
   const std::array<uint8_t, CommonFlagsLen> packedCommonFlags = ToBytes(commonFlags);

   const MessageHeader::SegmentType segmentType = aPacket.getSegmentType();
   const std::array<uint8_t, SegmentTypeLen> packedSegmentType = ToBytes(segmentType);

   // Get items by value from payload
   const Payload& payload = aPacket.getPayload();
   const PayloadType payloadType = payload.getType();
   const uint32_t rawPayloadType = payloadType.getType();
   const std::array<uint8_t, PayloadTypeLen> packedPayloadType = ToBytes(rawPayloadType);

   const size_t payloadSize = payload.getLength();
   const std::array<uint8_t, PayloadSizeLen> packedPayloadSize = ToBytes(payloadSize);

   static_assert(TotalPacketSize < BufLen);
   assert(payloadSize < PayloadDataLen);

   const uint8_t* payloadData = payload.getRawPayload();
   std::array<uint8_t, MaxPayloadDataSize> targetData{};
   memcpy(targetData.data(), payloadData, payloadSize);

   // Merge them all into one packed array
   const auto merged = Concatenate(
      packedVersion,
      packedDeviceId,
      packedStreamId,
      packedSequenceCounter,
      packedTimestamp,
      packedInterfaceId,
      packedVendorId,
      packedCommonFlags,
      packedSegmentType,
      packedPayloadType,
      packedPayloadSize,
      targetData);

   return merged;
}

Packet StackMemPacketEncoder::Decode(const std::array<uint8_t, TotalPacketSize>& aRawPayload) const
{
   size_t i = 0;

   // Get version
   std::array<uint8_t, VersionLen> versionArr;
   for (size_t j{0}; j < VersionLen; ++j)
   {
      versionArr[j] = aRawPayload[i++];
   }
   const uint8_t version = FromBytes<uint8_t>(versionArr);

   // Get device id
   std::array<uint8_t, DeviceIdLen> deviceIdArr;
   for (size_t j{0}; j < DeviceIdLen; ++j)
   {
      deviceIdArr[j] = aRawPayload[i++];
   }
   const uint16_t deviceId = FromBytes<uint16_t>(deviceIdArr);

   // Get stream id
   std::array<uint8_t, StreamIdLen> streamIdArr;
   for (size_t j{0}; j < StreamIdLen; ++j)
   {
      streamIdArr[j] = aRawPayload[i++];
   }
   const uint8_t streamId = FromBytes<uint8_t>(streamIdArr);

   // Get sequence counter
   std::array<uint8_t, SequenceCounterLen> sequenceCounterArr;
   for (size_t j{0}; j < SequenceCounterLen; ++j)
   {
      sequenceCounterArr[j] = aRawPayload[i++];
   }
   const uint16_t sequenceCounter = FromBytes<uint16_t>(sequenceCounterArr);

   // Get timestamp
   std::array<uint8_t, TimestampLen> timestampArr;
   for (size_t j{0}; j < TimestampLen; ++j)
   {
      timestampArr[j] = aRawPayload[i++];
   }
   const uint64_t timestamp = FromBytes<uint64_t>(timestampArr);

   // Get interface id
   std::array<uint8_t, InterfaceIdLen> interfaceIdArr;
   for (size_t j{0}; j < InterfaceIdLen; ++j)
   {
      interfaceIdArr[j] = aRawPayload[i++];
   }
   const uint32_t interfaceId = FromBytes<uint32_t>(interfaceIdArr);

   // Get vendor id
   std::array<uint8_t, VendorIdLen> vendorIdArr;
   for (size_t j{0}; j < VendorIdLen; ++j)
   {
      vendorIdArr[j] = aRawPayload[i++];
   }
   const uint16_t vendorId = FromBytes<uint16_t>(vendorIdArr);

   // Get common flags
   std::array<uint8_t, CommonFlagsLen> commonFlagsArr;
   for (size_t j{0}; j < CommonFlagsLen; ++j)
   {
      commonFlagsArr[j] = aRawPayload[i++];
   }
   const uint8_t commonFlags = FromBytes<uint8_t>(commonFlagsArr);

   // Get segment type
   std::array<uint8_t, SegmentTypeLen> segmentTypeArr;
   for (size_t j{0}; j < SegmentTypeLen; ++j)
   {
      segmentTypeArr[j] = aRawPayload[i++];
   }
   const auto segmentType = static_cast<MessageHeader::SegmentType>(FromBytes<uint8_t>(segmentTypeArr));

   // Get payload type
   std::array<uint8_t, PayloadTypeLen> payloadTypeArr;
   for (size_t j{0}; j < PayloadTypeLen; ++j)
   {
      payloadTypeArr[j] = aRawPayload[i++];
   }
   const auto payloadType = static_cast<PayloadType>(FromBytes<uint32_t>(payloadTypeArr));

   // Get payload size
   std::array<uint8_t, PayloadSizeLen> payloadSizeArr;
   for (size_t j{0}; j < PayloadSizeLen; ++j)
   {
      payloadSizeArr[j] = aRawPayload[i++];
   }
   const size_t payloadSize = FromBytes<size_t>(payloadSizeArr);

   // Get payload data
   std::array<uint8_t, MaxPayloadDataSize> payloadDataArr;
   assert(payloadSize < MaxPayloadDataSize);
   for (size_t j{0}; j < payloadSize; ++j)
   {
      payloadDataArr[j] = aRawPayload[i++];
   }

   Packet packet{};
   packet.setVersion(version);
   packet.setDeviceId(deviceId);
   packet.setStreamId(streamId);
   packet.setSequenceCounter(sequenceCounter);
   packet.setTimestamp(timestamp);
   packet.setInterfaceId(interfaceId);
   packet.setVendorId(vendorId);
   packet.setCommonFlags(commonFlags);
   packet.setSegmentType(segmentType);
   const Payload payload{payloadType, payloadDataArr.data(), payloadSize};
   packet.setPayload(payload);

   return packet;
}
