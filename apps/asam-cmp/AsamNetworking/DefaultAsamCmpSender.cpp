#include "pch.h"
#include "DefaultAsamCmpSender.h"
#include "Helpers.h"

using namespace ASAM::CMP;
using namespace asamNetworking;

void DefaultAsamCmpSender::OnCanPayloadTx(const CanPayload& aCanPayload)
{
    const std::string reportMessage = "Transmitted packet with CAN-payload of '"
                                      + std::to_string(aCanPayload.getLength())
                                      + "' bytes";
    Report(reportMessage, report::nenNote);
}

void DefaultAsamCmpSender::OnLinPayloadTx(const LinPayload& aLinPayload)
{
    const std::string reportMessage = "Transmitted packet with LIN-payload of '"
                                      + std::to_string(aLinPayload.getLength())
                                      + "' bytes";
    Report(reportMessage, report::nenNote);
}

void DefaultAsamCmpSender::OnEthernetPayloadTx(const EthernetPayload& anEthPayload)
{
    const std::string reportMessage = "Transmitted packet with ETH-payload of '"
                                      + std::to_string(anEthPayload.getLength())
                                      + "' bytes";
    Report(reportMessage, report::nenNote);
}

void DefaultAsamCmpSender::OnPacketTx(const Packet& aPacket)
{
    IAsamCmpSender::OnPacketTx(aPacket);
    uint64_t timestamp = aPacket.getTimestamp();
    const std::string reportMessage = "Transmitted packet with timestamp: '" + std::to_string(timestamp) + "'";
    Report(reportMessage, report::nenNote);
}
