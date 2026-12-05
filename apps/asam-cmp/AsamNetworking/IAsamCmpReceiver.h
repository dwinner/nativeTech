#pragma once

#include "Packet.h"
#include "can_payload.h"
#include "ethernet_payload.h"
#include "lin_payload.h"

class IAsamCmpReceiver
{
public:
    virtual ~IAsamCmpReceiver() = default;

    virtual void OnCanPayloadRx(const ASAM::CMP::CanPayload& aCanPayload) = 0;

    virtual void OnLinPayloadRx(const ASAM::CMP::LinPayload& aLinPayload) = 0;

    virtual void OnEthernetPayloadRx(const ASAM::CMP::EthernetPayload& anEthPayload) = 0;

    virtual void OnPacketRx(const ASAM::CMP::Packet& aPacket);
};
