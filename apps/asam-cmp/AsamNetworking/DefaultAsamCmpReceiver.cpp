#include "pch.h"
#include "DefaultAsamCmpReceiver.h"
#include "Helpers.h"

using namespace ASAM::CMP;
using namespace asamNetworking;

void DefaultAsamCmpReceiver::OnCanPayloadRx(const CanPayload& aCanPayload)
{
   const std::string reportMessage = "Received packet with CAN-payload of '"
                                     + std::to_string(aCanPayload.getLength())
                                     + "' bytes";
   Report(reportMessage, report::nenNote);
}

void DefaultAsamCmpReceiver::OnLinPayloadRx(const LinPayload& aLinPayload)
{
   const std::string reportMessage = "Received packet with LIN-payload of '"
                                     + std::to_string(aLinPayload.getLength())
                                     + "' bytes";
   Report(reportMessage, report::nenNote);
}

void DefaultAsamCmpReceiver::OnEthernetPayloadRx(const EthernetPayload& anEthPayload)
{
   const std::string reportMessage = "Received packet with ETH-payload of '"
                                     + std::to_string(anEthPayload.getLength())
                                     + "' bytes";
   Report(reportMessage, report::nenNote);
}

void DefaultAsamCmpReceiver::OnPacketRx(const Packet& aPacket)
{
   IAsamCmpReceiver::OnPacketRx(aPacket);
   const uint64_t timestamp = aPacket.getTimestamp();
   const std::string reportMessage = "Received packet with timestamp: '" + std::to_string(timestamp) + "'";
   Report(reportMessage, report::nenNote);
}
