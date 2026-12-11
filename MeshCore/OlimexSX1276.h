#pragma once

// Olimex LoRa915 Rev C (genuine Semtech SX1276), from the Olimex LoRa868/LoRa915 user manual
// (rev 2.0) and the module schematics (Rev B, Rev C):
//  - Only RFO_HF reaches the u.FL. PA_BOOST (SX1276 pin 27) is not connected, so RadioLib's
//    default PA_BOOST path would put no power into the antenna.
//  - RFO_HF tops out at about +14 dBm (RegPaConfig 0x7E), so the power is capped there.
//  - Genuine SX1276, not an RFM95W clone: no clone workarounds are needed.
//
// CustomSX1276 calls begin() with LORA_TX_POWER, and RadioLibWrapper::setTxPower() calls
// setOutputPower(dbm); both reach this override, so every power change uses RFO.

#include <helpers/radiolib/CustomSX1276.h>

#define OLIMEX_RFO_MIN_DBM -3 // RadioLib's lowest RFO setting
#define OLIMEX_RFO_MAX_DBM 14

class OlimexSX1276 : public CustomSX1276 {
public:
  OlimexSX1276(Module *mod) : CustomSX1276(mod) { }

  using SX1276::setOutputPower;

  int16_t setOutputPower(int8_t power) override {
    if (power > OLIMEX_RFO_MAX_DBM) power = OLIMEX_RFO_MAX_DBM;
    if (power < OLIMEX_RFO_MIN_DBM) power = OLIMEX_RFO_MIN_DBM;
    return SX1276::setOutputPower(power, true); // force RFO
  }
};
