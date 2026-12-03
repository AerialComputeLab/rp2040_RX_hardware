# Bill of Materials: 2.4 GHz receiver (carrier board)

Taken from `carrier_board_2400.kicad_sch`. One receiver needs:

| Ref | Qty | Part | Value / description | Package / footprint | Notes |
|---|---|---|---|---|---|
| A1 | 1 | Raspberry Pi Pico W | RP2040 + CYW43439 WiFi module (SC0918) | `Raspberry_Pi_Pico_W_SMD` (castellated, soldered flat) | Buy the version **without headers** (not the Pico WH) |
| A2 | 1 | RF Solutions LAMBDA80C-24S | SX1280 2.4 GHz module, u.FL antenna connector | `Lambda80C-24S` (SMD) | Use the rev 2 pinout (DS-LAMBDA80-2), which has a BUSY pin and no TX/RX switch pins |
| C1 | 1 | Capacitor | 100 nF, X7R, ≥ 10 V | 0805 | Decoupling at the LAMBDA80 Vcc pin |
| D1 | 1 | Schottky diode | B5819W, 40 V 1 A | SOD-123 | FC 5 V → Pico VSYS, so USB and FC power can be connected together |
| D2 | 1 | LED | Status LED, any colour | 0805 | Driven from GP10 |
| R1 | 1 | Resistor | 330 Ω, 1/8 W | 0805 | LED current limit |
| J1 | 1 | Solder pads | 1×4 FC connection | `FC_Pads_1x4_SMD` | Pads only, nothing to buy; see pinout below |
| PCB | 1 | Carrier board | 2-layer, 1.6 mm, 28.5 × 53.5 mm (13 × 10 mm notch in one end) | — | From `carrier_board_2400.kicad_pcb` |

## Off-board parts

| Qty | Part | Notes |
|---|---|---|
| 1 | 2.4 GHz antenna, u.FL (IPEX-1) | Fit it before powering the receiver |
| 4 | Wires to the flight controller | Silicone wire, 26–30 AWG |

## J1 pinout (to the flight controller)

| Pad | Signal | Connects to |
|---|---|---|
| 1 | GND | FC GND |
| 2 | 5 V in | FC 5 V (through D1 to VSYS) |
| 3 | GP0 (UART0 TX) | FC UART RX (CRSF) |
| 4 | GP1 (UART0 RX) | FC UART TX (CRSF) |
