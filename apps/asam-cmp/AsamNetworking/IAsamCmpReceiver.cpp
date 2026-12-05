#include "pch.h"
#include "IAsamCmpReceiver.h"

void IAsamCmpReceiver::OnPacketRx(const ASAM::CMP::Packet& aPacket)
{
    using namespace ASAM::CMP;

    const auto& payload = aPacket.getPayload();

    // Dispatch to implementor according to payload type
    if (payload.getType() == PayloadType::can)
    {
        const CanPayload canPayload{
            payload.getRawPayload(),
            payload.getLength()
        };
        this->OnCanPayloadRx(canPayload);
    }
    else if (payload.getType() == PayloadType::ethernet)
    {
        const EthernetPayload ethernetPayload{
            payload.getRawPayload(),
            payload.getLength()
        };
        this->OnEthernetPayloadRx(ethernetPayload);
    }
    else if (payload.getType() == PayloadType::lin)
    {
        const LinPayload linPayload{
            payload.getRawPayload(),
            payload.getLength()
        };
        this->OnLinPayloadRx(linPayload);
    }
}
