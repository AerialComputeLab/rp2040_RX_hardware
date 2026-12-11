#include <Arduino.h>
#include "target.h"
#include <helpers/ArduinoHelpers.h>

OlimexPicoWBoard board;

// SX1276 on SPI0. DIO0 is the RX/TX-done IRQ. DIO1 is CAD detected / RX timeout 
RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_0, P_LORA_RESET, P_LORA_DIO_1, SPI);

WRAPPER_CLASS radio_driver(radio, board);

VolatileRTCClock fallback_clock;
AutoDiscoverRTCClock rtc_clock(fallback_clock);
SensorManager sensors;

bool radio_init() {
  rtc_clock.begin(Wire);

  // std_init() sets the SPI0 pins from P_LORA_* and starts SPI. RadioLib drives NSS as a GPIO,
  // at its default 2 MHz SCK (the Olimex module allows up to 10 MHz).
  return radio.std_init(&SPI);
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng);  // create new random identity
}
