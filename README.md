# RP2040 ExpressLRS Reciever Hardware

This repo contains hardware design files for FPV drone recievers that are meant to pair with a port of the excellent ExpressLRS reciever firmware which runs on an RP2040 microcontroller. The ported fimware can be found [here](https://github.com/AerialComputeLab/ExpressLRS/tree/rp2040_port)

There are two versions of the reciever: a 900Mhz version and a 2400Mhz version. Currently, both versions have 3 main components: a raspberry pi pico W, a LoRa module, and a custom carrier board for combining the other components. Links for these modules are below.

## Modules

| Module | Used in | Link |
|---|---|---|
| Raspberry Pi Pico W | Both receivers | [raspberrypi.com](https://www.raspberrypi.com/products/raspberry-pi-pico/) |
| Olimex LoRa915 (SX1276, 900 MHz) | `carrier_board_900_v2` | [olimex.com](https://www.olimex.com/Products/IoT/LoRa/LoRa915/open-source-hardware) |
| RF Solutions LAMBDA80C-24S (SX1280, 2.4 GHz) | `carrier_board_2400` | [rfsolutions.co.uk](https://www.rfsolutions.co.uk/radio-modules/lambda80-lora-transceiever-module-2-4ghz-featuring-semtech-sx1280/) |


## Other Uses

LoRa radio modules are becoming more widespread every day for distributed and long range commumications. Because of this, the boards in this repo can be used for things beyond a drone reciever. Below are descriptions of other uses for this hardware and the setup process for each.

### Meshtastic

Meshtastic is an open source software suite for distributed communications via LoRa. Meshtastic has very thorough documentation which can give more details about the software, its uses, and configurations. The documentation can be found [here](https://meshtastic.org/docs/introduction/).

#### Flashing and Setup

Since this is DIY hardware, you won't be able to flash using the standard meshtastic web flasher. You'll need to clone the meshtastic repo, and build from source.
1. First clone the meshtastic repo: `git clone https://github.com/meshtastic/firmware.git && cd firmware`
2. Next make a new directory for the board variant files and copy them from this repo:
    ```bash
    cd firmware
    mkdir -p variants/rp2040/diy/picow_olimex_lora915/
    cp ../rp2040_rx_hardware/meshtastic/* variants/rp2040/diy/picow_olimex_lora915/
    ``` 


3. Now  setup the build environment. You can follow the meshtastic guide for setting up your build environment found [here](https://meshtastic.org/docs/development/firmware/build/). Alternatively if you are on linux and are comfortable in the CLI you can follow the guide for installing platformIO [here](https://docs.piolabs.com/get-started/install/pip). 

4. Once platformIO is installed, if you are on linux you will mostly likely need to update your udev rules. Follow the platformIO guide on that [here](https://docs.piolabs.com/get-started/install/udev-rules)  


5. If this is your fist time flashing the pico with platformIO, you will need to put it in USB mass storage mode (aka bootloader mode). Do this by holding the "BOOTSEL" button on your pico while plugging in the USB cable.

6. Now you can follow the build steps from the meshatastic build page linked in step 3 or run the following in your CLI:
    ```bash
    pio run -e picow_olimex_lora915 -t upload
    ```

#### Connecting to your new node

There are a variety of ways you connect to your meshtastic node and start talking on a mesh. It is recommended to use the [web client](https://meshtastic.org/docs/software/web-client/) or the [desktop app](https://meshtastic.org/docs/software/android/user/desktop/). You can find a full list of ways to connect to a node [here](https://meshtastic.org/docs/software/).


### MeshCore

MeshCore is another open source software suite for distributed communications with LoRa. MeshCore is an excellent alternative to meshtastic. More information about MeshCore can be found [here](https://meshcore.io/)

#### Flashing and Setup

The process for this is very similar to the process for meshtastic:
 
1. clone the repo: `git clone https://github.com/meshcore-dev/MeshCore.git && cd MeshCore`
2. Make a new directory for the board variant and copy files over from this repo:
    ```bash
    cd MeshCore
    mkdir -p variants/picow_olimex_lora915
    cp ../rp2040_rx_hardware/Meshcore/* variants/picow_olimex_lora915
    ```
3. [Install plaformIO](https://docs.piolabs.com/get-started/install/pip) and [update your udev rules](https://docs.piolabs.com/get-started/install/udev-rules) if you are on Linux.
4. Put the pico in USB mass storage/bootloader mode by pressing the "BOOTSEL" button while plugging in the USB cable.
5. Run the build for the firmware variant you want (in this example we'll do companion over USB): `pio run -e PicoW_Olimex915_companion_radio_usb -t upload`
