#pragma once

#include "IAsamCmpReceiver.h"

class DefaultAsamCmpReceiver final : public IAsamCmpReceiver
{
public:
    ~DefaultAsamCmpReceiver() override = default;

    DefaultAsamCmpReceiver() = default;

    DefaultAsamCmpReceiver(const DefaultAsamCmpReceiver& other) = default;

    DefaultAsamCmpReceiver(DefaultAsamCmpReceiver&& other) noexcept = default;

    DefaultAsamCmpReceiver& operator=(DefaultAsamCmpReceiver other) = delete;

    DefaultAsamCmpReceiver& operator=(DefaultAsamCmpReceiver&& other) noexcept = default;

    void OnCanPayloadRx(const ASAM::CMP::CanPayload& aCanPayload) override;

    void OnLinPayloadRx(const ASAM::CMP::LinPayload& aLinPayload) override;

    void OnEthernetPayloadRx(const ASAM::CMP::EthernetPayload& anEthPayload) override;

    void OnPacketRx(const ASAM::CMP::Packet& aPacket) override;
};
