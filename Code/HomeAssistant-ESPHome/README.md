# EPEM Home Assistant and ESPHome

Use ESPHome to connect your EPEM energy monitor to Home Assistant. The [DitroniX Home Assistant area](https://docs.ditronix.net/projects/home-assistant/) brings together setup guidance, board examples and supporting components.

## Choose the component for your EPEM

| EPEM metering device | ESPHome support | Where to start |
| --- | --- | --- |
| **ATM90E36 (EPEM E36)** | Uses the DitroniX external component in `components/ATM90E36`. | [EPEM ATM90E36 examples](https://docs.ditronix.net/code/Home-Assistant-Dev/YAML%20Examples/EPEM%20ATM90E36/) and [ATM90E36 component](https://docs.ditronix.net/code/Home-Assistant-Dev/components/ATM90E36/). |
| **ATM90E32 (EPEM E32)** | Supported directly within ESPHome by the built-in `atm90e32` sensor platform; the DitroniX ATM90E36 external component is not needed. | [ESPHome ATM90E32 documentation](https://esphome.io/components/sensor/atm90e32/). |

For EPEM E36, start with the example YAML in the Home Assistant area. Its `external_components` section loads `ATM90E36` from the DitroniX Home-Assistant-Dev repository. The [component page](https://docs.ditronix.net/code/Home-Assistant-Dev/components/ATM90E36/) provides access to the implementation used by those examples.

Check the fitted metering device and board revision before choosing a configuration. Review the SPI pins, chip-select, network settings and calibration values for your board, supply your own local secrets, and validate the YAML in ESPHome Device Builder before installing. The E32 and E36 configurations are not interchangeable.

The examples below cover additional EPEM networking and display features.

## Getting started

Open an example from this folder, read its local README and source configuration, select the matching board and port, install the required libraries, and upload using the documented serial settings.

**ESPHome setup** · Choose the YAML for your board and example. The YAML sets the board to `esp32-c6-devkitc-1`. Fill in any required `!secret` values in your local `secrets.yaml`. Validate the YAML in ESPHome Device Builder before installing it.

<!-- ditronix-code-index -->
## Example index

Read the selected example’s configuration and any companion setup notes before validating or installing it. Check board pins, calibration, network settings and your own credentials before flashing.

### Communications

| Example or folder | What it provides |
| --- | --- |
| [EPEM Ethernet Example](EPEM%20Ethernet%20Example/) | Check wired Ethernet link and network setup. |
| [EPEM WiFI Example](EPEM%20WiFI%20Example/) | Use the Wi-Fi interface in a board-specific example. |

### Display and storage

| Example or folder | What it provides |
| --- | --- |
| [EPEM OLED Example](EPEM%20OLED%20Example/) | Exercise the OLED display and verify the output shown. |
<!-- /ditronix-code-index -->

**EPEM ESP32-C6 ATM90E36 Ethernet Power Energy Monitor SDK**

------------

This folder contains Example Source Code and Information to help you develop and experiment, using the EPEM Example Source Code.

For configuration information, please see README in root of the GitHub Code folder.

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
