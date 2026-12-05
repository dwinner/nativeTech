#pragma once
#include "IAsamCmpSender.h"

class DefaultAsamCmpSender final : public IAsamCmpSender
{
public:
    ~DefaultAsamCmpSender() override = default;

    DefaultAsamCmpSender() = default;

    DefaultAsamCmpSender(const DefaultAsamCmpSender& other) = default;

    DefaultAsamCmpSender(DefaultAsamCmpSender&& other) noexcept = default;

    DefaultAsamCmpSender& operator=(DefaultAsamCmpSender other) = delete;

    DefaultAsamCmpSender& operator=(DefaultAsamCmpSender&& other) noexcept = default;

    void OnCanPayloadTx(const ASAM::CMP::CanPayload& aCanPayload) override;

    void OnLinPayloadTx(const ASAM::CMP::LinPayload& aLinPayload) override;

    void OnEthernetPayloadTx(const ASAM::CMP::EthernetPayload& anEthPayload) override;

    void OnPacketTx(const ASAM::CMP::Packet& aPacket) override;
};
