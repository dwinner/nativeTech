#pragma once

#include "Packet.h"
#include "can_payload.h"
#include "ethernet_payload.h"
#include "lin_payload.h"

class IAsamCmpSender
{
public:
    virtual ~IAsamCmpSender() = default;

    virtual void OnCanPayloadTx(const ASAM::CMP::CanPayload& aCanPayload) = 0;

    virtual void OnLinPayloadTx(const ASAM::CMP::LinPayload& aLinPayload) = 0;

    virtual void OnEthernetPayloadTx(const ASAM::CMP::EthernetPayload& anEthPayload) = 0;

    virtual void OnPacketTx(const ASAM::CMP::Packet& aPacket);
};
