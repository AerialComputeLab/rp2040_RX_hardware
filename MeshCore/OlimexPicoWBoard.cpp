#include <Arduino.h>
#include <Wire.h>
#include "OlimexPicoWBoard.h"

void OlimexPicoWBoard::begin() {
  startup_reason = BD_STARTUP_NORMAL;

#ifdef P_LORA_TX_LED
  pinMode(P_LORA_TX_LED, OUTPUT);
  digitalWrite(P_LORA_TX_LED, LOW);
#endif

  // Nothing is on the default I2C pins (GP4/GP5); RTC auto-discovery finds no chip and
  // falls back to the volatile clock.
  Wire.begin();

  delay(10); // give the SX1276 time to power up
}
