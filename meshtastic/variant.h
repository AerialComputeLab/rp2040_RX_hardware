// Raspberry Pi Pico W + Olimex LoRa915 Rev C (genuine Semtech SX1276, 900 MHz)
// on the 900 MHz carrier board (rp2040_RX_hardware/carrier_board_900_v2).
//
// Olimex LoRa868/LoRa915 user manual (rev 2.0) and module schematics (Rev B, Rev C):
//  - SPI SCK up to 10 MHz. Meshtastic runs the radio SPI at 4 MHz.
//  - Genuine SX1276, not an RFM95W clone: no clone workarounds are needed.
//  - Only RFO_HF reaches the u.FL. PA_BOOST (SX1276 pin 27) is not connected, so the
//    PA_BOOST path (RadioLib's default for SX127x) would put no power into the antenna.
//    RFO_HF tops out at about +14 dBm, so the TX power is capped there.
//  - 3.3 V supply, 120 mA peak in TX. The Pico W 3V3(OUT) regulator supplies it.
//  - The module has no antenna: fit one to the u.FL before the radio transmits.

#define ARDUINO_ARCH_AVR // as in the other rp2040 variants

#ifndef HAS_WIFI
#define HAS_WIFI 1
#endif

// Status LED: GP10 -> 330R -> LED -> GND (the Pico W onboard LED is on the CYW43)
#define LED_POWER 10

// No user button, battery divider, screen or GPS on this board.
// Never use GP23, GP24, GP25 or GP29: they are the CYW43 WiFi link on the Pico W.
// GP0/GP1 (UART0) go to the flight-controller pads and are left free.

#define USE_RF95    // SX1276
#define USE_RF95_RFO // RFO_HF output, see above
#define RF95_MAX_POWER 14

#undef LORA_SCK
#undef LORA_MISO
#undef LORA_MOSI
#undef LORA_CS

// SPI0, default `SPI` object
#define LORA_MISO 16
#define LORA_CS 17
#define LORA_SCK 18
#define LORA_MOSI 19

#define LORA_DIO0 20 // RX/TX done IRQ
#define LORA_RESET 21
#define LORA_DIO1 22 // jumper wire from GP22 (Pico pin 29) to module pad 12; not routed on the carrier PCB
#define LORA_DIO2 RADIOLIB_NC
#define LORA_DIO3 RADIOLIB_NC
