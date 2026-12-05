#include "pch.h"
#include "VecPacketEncoder.h"
#include "Helpers.h"
#include <cassert>

std::vector<uint8_t> VecPacketEncoder::Encode(const ASAM::CMP::Packet& aPacket) const
{
   using namespace ASAM::CMP;
   using namespace asamNetworking;

   // Get items by value from packet
   const uint8_t version = aPacket.getVersion();
   std::vector<uint8_t> packedVersion = ToBytes(version);

   const uint16_t deviceId = aPacket.getDeviceId();
   std::vector<uint8_t> packedDeviceId = ToBytes(deviceId);

   const uint8_t streamId = aPacket.getStreamId();
   std::vector<uint8_t> packedStreamId = ToBytes(streamId);

   const uint16_t sequenceCounter = aPacket.getSequenceCounter();
   std::vector<uint8_t> packedSequenceCounter = ToBytes(sequenceCounter);

   const uint64_t timestamp = aPacket.getTimestamp();
   std::vector<uint8_t> packedTimestamp = ToBytes(timestamp);

   const uint32_t interfaceId = aPacket.getInterfaceId();
   std::vector<uint8_t> packedInterfaceId = ToBytes(interfaceId);

   const uint16_t vendorId = aPacket.getVendorId();
   std::vector<uint8_t> packedVendorId = ToBytes(vendorId);

   const uint8_t commonFlags = aPacket.getCommonFlags();
   std::vector<uint8_t> packedCommonFlags = ToBytes(commonFlags);

   const MessageHeader::SegmentType segmentType = aPacket.getSegmentType();
   std::vector<uint8_t> packedSegmentType = ToBytes(segmentType);

   // Get items by value from payload
   const Payload& payload = aPacket.getPayload();
   const PayloadType payloadType = payload.getType();
   const uint32_t rawPayloadType = payloadType.getType();
   std::vector<uint8_t> packedPayloadType = ToBytes(rawPayloadType);

   const size_t payloadSize = payload.getLength();
   std::vector<uint8_t> packedPayloadSize = ToBytes(payloadSize);

   static_assert(TotalPacketSize < BufLen);
   assert(payloadSize < PayloadDataLen);

   const uint8_t* payloadData = payload.getRawPayload();
   std::vector<uint8_t> targetData;
   targetData.resize(payloadSize);
   memcpy(targetData.data(), payloadData, payloadSize);

   // Merge them all into one vector
   std::vector<uint8_t> merged;
   merged.reserve(TotalPacketSize);
   merged.insert(merged.end(), packedVersion.begin(), packedVersion.end());
   merged.insert(merged.end(), packedDeviceId.begin(), packedDeviceId.end());
   merged.insert(merged.end(), packedStreamId.begin(), packedStreamId.end());
   merged.insert(merged.end(), packedSequenceCounter.begin(), packedSequenceCounter.end());
   merged.insert(merged.end(), packedTimestamp.begin(), packedTimestamp.end());
   merged.insert(merged.end(), packedInterfaceId.begin(), packedInterfaceId.end());
   merged.insert(merged.end(), packedVendorId.begin(), packedVendorId.end());
   merged.insert(merged.end(), packedCommonFlags.begin(), packedCommonFlags.end());
   merged.insert(merged.end(), packedSegmentType.begin(), packedSegmentType.end());
   merged.insert(merged.end(), packedPayloadType.begin(), packedPayloadType.end());
   merged.insert(merged.end(), packedPayloadSize.begin(), packedPayloadSize.end());
   merged.insert(merged.end(), targetData.begin(), targetData.end());

   return merged;
}

ASAM::CMP::Packet VecPacketEncoder::Decode(const std::vector<uint8_t>& aRawPayload) const
{
   using namespace ASAM::CMP;
   using namespace asamNetworking;

   assert(aRawPayload.size() < TotalPacketSize);
   size_t i = 0;

   // Get version
   std::vector<uint8_t> versionVec;
   versionVec.reserve(VersionLen);
   for (size_t j{0}; j < VersionLen; ++j)
   {
      versionVec.push_back(aRawPayload[i++]);
   }
   uint8_t version = FromBytes<uint8_t>(versionVec);

   // Get device id
   std::vector<uint8_t> deviceIdVec;
   deviceIdVec.reserve(DeviceIdLen);
   for (size_t j{0}; j < DeviceIdLen; ++j)
   {
      deviceIdVec.push_back(aRawPayload[i++]);
   }
   uint16_t deviceId = FromBytes<uint16_t>(deviceIdVec);

   // Get stream id
   std::vector<uint8_t> streamIdVec;
   streamIdVec.reserve(StreamIdLen);
   for (size_t j{0}; j < StreamIdLen; ++j)
   {
      streamIdVec.push_back(aRawPayload[i++]);
   }
   uint8_t streamId = FromBytes<uint8_t>(streamIdVec);

   // Get sequence counter
   std::vector<uint8_t> sequenceCounterVec;
   sequenceCounterVec.reserve(SequenceCounterLen);
   for (size_t j{0}; j < SequenceCounterLen; ++j)
   {
      sequenceCounterVec.push_back(aRawPayload[i++]);
   }
   uint16_t sequenceCounter = FromBytes<uint16_t>(sequenceCounterVec);

   // Get timestamp
   std::vector<uint8_t> timestampVec;
   timestampVec.reserve(TimestampLen);
   for (size_t j{0}; j < TimestampLen; ++j)
   {
      timestampVec.push_back(aRawPayload[i++]);
   }
   uint64_t timestamp = FromBytes<uint64_t>(timestampVec);

   // Get interface id
   std::vector<uint8_t> interfaceIdVec;
   interfaceIdVec.reserve(InterfaceIdLen);
   for (size_t j{0}; j < InterfaceIdLen; ++j)
   {
      interfaceIdVec.push_back(aRawPayload[i++]);
   }
   uint32_t interfaceId = FromBytes<uint32_t>(interfaceIdVec);

   // Get vendor id
   std::vector<uint8_t> vendorIdVec;
   vendorIdVec.reserve(VendorIdLen);
   for (size_t j{0}; j < VendorIdLen; ++j)
   {
      vendorIdVec.push_back(aRawPayload[i++]);
   }
   uint16_t vendorId = FromBytes<uint16_t>(vendorIdVec);

   // Get common flags
   std::vector<uint8_t> commonFlagsVec;
   commonFlagsVec.reserve(CommonFlagsLen);
   for (size_t j{0}; j < CommonFlagsLen; ++j)
   {
      commonFlagsVec.push_back(aRawPayload[i++]);
   }
   uint8_t commonFlags = FromBytes<uint8_t>(commonFlagsVec);

   // Get segment type
   std::vector<uint8_t> segmentTypeVec;
   segmentTypeVec.reserve(SegmentTypeLen);
   for (size_t j{0}; j < SegmentTypeLen; ++j)
   {
      segmentTypeVec.push_back(aRawPayload[i++]);
   }
   auto segmentType = static_cast<MessageHeader::SegmentType>(FromBytes<uint8_t>(segmentTypeVec));

   // Get payload type
   std::vector<uint8_t> payloadTypeVec;
   payloadTypeVec.reserve(PayloadTypeLen);
   for (size_t j{0}; j < PayloadTypeLen; ++j)
   {
      payloadTypeVec.push_back(aRawPayload[i++]);
   }
   auto payloadType = static_cast<PayloadType>(FromBytes<uint32_t>(payloadTypeVec));

   // Get payload size
   std::vector<uint8_t> payloadSizeVec;
   payloadSizeVec.reserve(PayloadSizeLen);
   for (size_t j{0}; j < PayloadSizeLen; ++j)
   {
      payloadSizeVec.push_back(aRawPayload[i++]);
   }
   size_t payloadSize = FromBytes<size_t>(payloadSizeVec);

   // Get payload data
   std::vector<uint8_t> payloadDataVec;
   payloadDataVec.reserve(payloadSize);
   for (size_t j{0}; j < payloadSize; ++j)
   {
      payloadDataVec.push_back(aRawPayload[i++]);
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
   Payload payload{payloadType, payloadDataVec.data(), payloadSize};
   packet.setPayload(payload);

   return packet;
}
