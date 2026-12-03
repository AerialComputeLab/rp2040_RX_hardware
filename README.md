# RP2040 ExpressLRS Reciever Hardware

This repo contains hardware design files for FPV drone recievers that are meant to pair with a port of the excellent ExpressLRS reciever firmware which runs on an RP2040 microcontroller. The ported fimware can be found [here](https://github.com/AerialComputeLab/ExpressLRS/tree/rp2040_port)

There are two versions of the reciever: a 900Mhz version and a 2400Mhz version. Currently, both versions have 3 main components: a raspberry pi pico W, a LoRa module, and a custom carrier board for combining the other components. Links for these modules are below.

## Modules

| Module | Used in | Link |
|---|---|---|
| Raspberry Pi Pico W | Both receivers | [raspberrypi.com](https://www.raspberrypi.com/products/raspberry-pi-pico/) |
| Olimex LoRa915 (SX1276, 900 MHz) | `carrier_board_900_v2` | [olimex.com](https://www.olimex.com/Products/IoT/LoRa/LoRa915/open-source-hardware) |
| RF Solutions LAMBDA80C-24S (SX1280, 2.4 GHz) | `carrier_board_2400` | [rfsolutions.co.uk](https://www.rfsolutions.co.uk/radio-modules/lambda80-lora-transceiever-module-2-4ghz-featuring-semtech-sx1280/) |
