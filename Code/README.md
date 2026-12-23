# EPEM

<!-- ditronix-code-introduction -->
Use this folder to explore the code and firmware for **EPEM**. The available folders include `ArduinoIDE`, `HomeAssistant-ESPHome`, `PlatformIO`, `Tasmota`. Choose an example for your hardware, read its README, and check its dependencies and configuration before building or uploading.
<!-- /ditronix-code-introduction -->

<!-- ditronix-guide-links -->
## Find a guide

[Project overview](https://docs.ditronix.net/projects/epem/) · [Jumper settings](https://docs.ditronix.net/projects/epem/Jumper-Settings-and-Testing) · [Home Assistant](https://docs.ditronix.net/projects/epem/Home-Assistant-and-ESPHome) · [Board devices](https://docs.ditronix.net/projects/epem/Board-Devices-and-Functions) · [Board updates](https://docs.ditronix.net/projects/epem/Updates) · [Discussions](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/discussions)
<!-- /ditronix-guide-links -->

## Reference documents

- [Board devices and functions](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/wiki/Board-Devices-and-Functions)
- [CT clamps](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/wiki/AC-Current-and-Power---CT-Clamps)
- [Rogowski coils](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/wiki/AC-Current-and-Power---Rogowski-Coils)
- [ATM90E32 / ATM90E36 register reference](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/wiki/ATM90E32-ATM90E36-Registers)
- [ATM90E32AS firmware example values](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/wiki/ATM90E32AS-firmware-example-values)
- [ATM90E36A firmware example values](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/wiki/ATM90E36A-firmware-example-values)

<!-- ditronix-code-index -->
## Example index

Read the chosen example’s README, configuration and source header before building or flashing. Match its board or hardware revision, dependencies, upload port and serial settings to your setup.

### Getting started

| Example or folder | What it provides |
| --- | --- |
| [Arduino IDE](ArduinoIDE/) | Standalone Arduino sketches. Open a sketch from its own folder and follow its board and library settings. |
| [PlatformIO](PlatformIO/) | PlatformIO projects with a platformio.ini for target board, libraries, upload and serial settings. |

### Integrations and applications

| Example or folder | What it provides |
| --- | --- |
| [Home Assistant and ESPHome](HomeAssistant-ESPHome/) | Home Assistant and ESPHome configuration or component examples for this board. |
| [Tasmota](Tasmota/) | Tasmota example files for this board. |
<!-- /ditronix-code-index -->

## Firmware tree

```text
Code/
├── ArduinoIDE/                       Standalone Arduino sketches
│   ├── ATM90E36_Test/                ATM90E36 energy monitor
│   ├── Comm_Port_Test/               Serial communications
│   ├── DS3231_Test/                  RTC
│   ├── ETH_Test/                     Ethernet
│   ├── Ethernet_Basic_Test/          Basic Ethernet
│   ├── FET_GP2_Test/                 FET GPIO2
│   ├── GetMAC_Serial_Test/           MAC address
│   ├── I2C_Port_Scanner_Test/        I²C scanner
│   ├── LED_GP22_LED_Test/            LED GPIO22
│   ├── OneWire_Temperature_Test/     OneWire temperature
│   ├── RGB_LED_Test/                 RGB LED
│   ├── RS_485_Comms_RX_Test/         RS-485 receive
│   ├── RS_485_Comms_TX_Test/         RS-485 transmit
│   ├── RS-485_Comms_Test/            RS-485 communications
│   ├── TMP102_Test/                  TMP102 temperature
│   └── WiFiScan_Test/                Wi-Fi scan
├── HomeAssistant-ESPHome/            Home Assistant and ESPHome examples
│   ├── EPEM Ethernet Example/        Ethernet integration
│   ├── EPEM OLED Example/            OLED integration
│   └── EPEM WiFI Example/            Wi-Fi integration
├── PlatformIO/                       PlatformIO projects
│   ├── FLEX LITE Test Code for EPEM ATM90E32/  ATM90E32 firmware
│   └── FLEX LITE Test Code for EPEM ATM90E36/  ATM90E36 firmware
└── Tasmota/                          Tasmota examples
    ├── EPEM Ethernet Example/        Ethernet configuration
    ├── EPEM OLED Example/            OLED configuration
    └── EPEM WiFI Example/            Wi-Fi configuration
```

This folder contains Example Source Code and Information to help you develop and experiment, using the **EPEM Ethernet Power Energy Monitor** board.

  The purpose of the test code is to cycle through the various main functions of the board, as part of board bring up testing and product learning.
 
The **EPEM** is **ESP32-C6** based and the following examples/information should help you get started.

# FLEX and Home Assistant (ESPHome)

**FLEX** is PlatformIO code which tests and runs on either the EPEM ATM90E32 or EPEM ATM90E326.

[FLEX can be found here](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/tree/main/Code/PlatformIO)

**Home Assistant (ESPHome)** support is also provided.

[Additional Home Assistant and ESPHome documentation](https://ditronix.github.io/code/Home-Assistant-Dev/components/)


# Example Environments

  

## * **Arduino IDE**

The Arduino IDE does not auto detect and allows you to manually set the board

Set the BOARD to any **ESP32-C6**.  Example board options include:
	 

 1. Adafruit Feather ESP32-C6
 2. DFRobot Beetle ESP32-C6

Arduino libraries specific for the code examples may need adding to your installation, as these are not automatically installed, unlike PlatformIO.

## * **PlatformIO**

When using PlatformIO code, the file *platformio.ini* should automatically load required libraries and configure board.   

The below example in *platfomio.ini* will configure the ESP32-C6.
 

	 - [env:esp32-c6-devkitm-1] 
	 - platform = espressif32 
	 - board = esp32-c6-devkitm-1 
	 - framework = arduino

Example PlatformIO will have the configuration set and libraries included, so this makes it easier.  Any libraries not installed, will automatically install.


## * **ESPHome**

In ESPHome you configure the board in the *yaml* code.

ESPHome unfortunately for some reason, does not list support for the ESP32-C6 within the code but it does work

In the later release of Home Assistant, this ESP32-C6 has native support.

The below example will configure the ESP32-C6.

	  - board: esp32-c6-devkitm-1
	  - flash_size: 4MB
	  - framework: type: esp-idf
	  - sdkconfig_options: CONFIG_ESPTOOLPY_FLASHSIZE_4MB: y


## * **Tasmota**

In Tasmota, you can:

	  -  set a template based on ESP32-C6

## * **MicroPython**

To flash, or program, a board in [MicroPython](https://micropython.org/download/ESP32_GENERIC_C6/), you will use the the esptool.py program. 

Details can be found [here] (https://docs.espressif.com/projects/esptool/en/latest/esp32c6/)


## * **LabVIEW**
This section is work in progress but with a focus on integrating the ESPuno Pi Zero, into the LabVIEW environment for training and experimenting.

The tutorial examples will be based on using LabVIEW Community Edition (which is free for non-commercial use).

## * **ThingSpeak**
[**ThingSpeak**](https://thingspeak.mathworks.com/) is a cloud base service.  It is free for small IoT Projects.

ThingSpeak (free version), offers up to four channels, each with 8 fields.   It is easy to setup and use, such as from IoT devices.

Data can be easily displayed on the web, mobile or tablets.  These consist of Graphs, Dials, Numeric and Lamp.

**Example Data**

Example output can be seen [here](https://thingspeak.mathworks.com/channels/2943970) 

Other Public Channels can be found [here](https://thingspeak.mathworks.com/channels/public)

# Flashing Speeds and Power

  
  - You may set the BAUD rate to 921600 to speed up flashing.
  - The SDK does NOT need external power to flash and will take Power from the USB 5V.
  

# Example Code

This test code is OPEN SOURCE and formatted for easier viewing.  

Although is is not intended for real world use, it may be freely used, or modified as needed to get your project up and running.

It is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.

# **Further Information**

Additional information, and other technical details on this project, may be found in the related repository pages.

**Repository Folders**

 - **Code** *(Code examples for Arduino  IDE, PlatformIO, ESPHome, Tasmota)*
 -  **Datasheets and Information** *(Component Datasheets, Schematics, Board Layouts, Photos, Technical Documentation)*
 - **Certification** *(Related Repository Project or Part, Certification Information)*

**Repository Tabs**

 - **Wiki** *(Related Repository Wiki pages and Technical User Information)*
 - **Discussions** *(Related Repository User Discussion Forum)*
 - **Issues** *(Related Repository Technical Issues and Fixes)*

***

[Project README](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor#readme)

## Further information

| Project resources | Community and support |
| --- | --- |
| [Code examples](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/tree/main/Code) for firmware and sketches | [Discussions](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/discussions) for questions and feedback |
| [Datasheets and information](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/tree/main/Documents) for hardware documentation | [Issues](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/issues) for bug reports and fixes |
| [Certification](https://github.com/DitroniX/EPEM-Ethernet-Power-Energy-Monitor/tree/main/Documents/Certification) for project and component records | [Contact DitroniX](https://ditronix.net/pages/contact) |
| [Project documentation](https://ditronix.github.io/projects/epem/) · [Product brochure](https://ditronix.github.io/projects/epem/brochure/) | [Other DitroniX projects](https://github.com/DitroniX?tab=repositories) |

[Hackster](https://www.hackster.io/DitroniX) · [X / Twitter](https://twitter.com/DitroniX) · [LinkedIn](https://www.linkedin.com/in/g8puo/) · [Support the STEM projects](https://www.buymeacoffee.com/DitroniX)

**Dave Williams · Maidstone, UK**

Electronics engineer, software developer, R&D support, RF engineering, product certification and testing, and STEM ambassador.

## STEM

**Supporting [STEM Learning](https://www.stem.org.uk/)**

Life is one long exciting learning curve, help others by setting the seed to knowledge.

<p align="center"><a href="https://www.stem.org.uk/"><img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/STEM%20Learning.png" alt="DitroniX supporting STEM Learning" width="49%"></a> <img src="https://raw.githubusercontent.com/DitroniX/DitroniX/main/Files/STEM%20Ambassadors%20Volunteer.png" alt="STEM Ambassadors Volunteer" width="49%"></p>
