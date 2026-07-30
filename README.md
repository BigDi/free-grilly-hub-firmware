# Free-Grilly Hub Firmware for Grilleye Max

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT) 

**Reviving your Grilleye Max thermometer with this community-driven firmware!**

---

<img width="823" height="564" alt="image" src="https://github.com/user-attachments/assets/9a72935c-6b91-450a-b318-8b493ba91b6c" />

---

**⚠️ IMPORTANT DISCLAIMER ⚠️**

* This firmware is unofficial and NOT affiliated with or endorsed by the original manufacturer (GrillEye® by G&C).
* Flashing custom firmware onto your device carries risks. You could potentially damage or "brick" your Grilleye Max.
* You proceed entirely **at your own risk**. The authors and contributors are not responsible for any damage to your device.
* Flashing custom firmware will void any remaining manufacturer warranty.

---

## About this Fork

This firmware is an extended version of the original [free-grilly](https://github.com/epiecs/free-grilly) project. 
It uses the fantastic fork by **BattloXX** as its technical foundation and was heavily modified to integrate perfectly into the **Free-Grilly Hub** ecosystem. 

A huge thank you to all previous authors and contributors who made this possible!

*Refactored and modernized with the support of Antigravity (Google DeepMind AI).*

## Our Key Features & Changes

In addition to the original features (like on-device temperature display, OTA updates, and custom probe support), this fork introduces several major improvements:

* **Home Assistant Auto Discovery:** Say goodbye to manual YAML configurations! This firmware automatically announces all sensors, probes, and target temperatures to Home Assistant via MQTT Auto Discovery. Just connect it to your broker, and the entities will appear magically.
* **Enhanced MQTT Integration:** The MQTT payload and structure have been heavily adapted to seamlessly work with the *Free-Grilly Hub* dashboard and other smart home systems. It now provides much clearer states for each probe.
* **Extended REST API:** The local REST API was expanded and optimized to allow direct interaction with the Free-Grilly Hub and third-party tools.
* **Free-Grilly Hub Compatibility:** Built to work out-of-the-box with the [Free-Grilly Hub](https://github.com/BigDi/free-grilly-hub) dashboard.

---

## Installation

For installation please refer to the [Flashing guide](docs/how_to_flash.md).

## First Use & WiFi Setup

1.  **Power On:** Turn on your Grilleye Max by pressing the side button. Once you hear the beeps you can release the button.
2.  **AP Mode:** The device will initially boot into Access Point (AP) mode. It will create its own WiFi network. *(FreeGrilly_xxxxxx)*
3.  If you cannot see this network, hold the side button for 2 seconds until you hear 2 beeps and then release the button. The screen will show you the name of the WiFi AP.
4.  **Connect to AP:** Using your phone or computer, connect to this new WiFi network.
5.  **Access Web Interface:** Open a web browser and navigate to `http://192.168.200.10`.
6.  **Configure WiFi:** Find the "Settings" page in the web interface. Select your home WiFi network (SSID), enter the password, and save.
7.  **Reconnect:** The Grilleye Max should now connect to your own WiFi network. Its IP address will be assigned by your router (The local AP will keep working as well).

## Usage & Controls

- **Temperatures:** Readings from connected probes are displayed on the device's screen and updated via MQTT / Web Interface.
- **Button Controls:**
  - Hold for 2 seconds to boot the device (2 beeps).
  - If booted, hold for 2 seconds until 2 beeps to view a status screen (IP, WiFi details).
  - Tap the button to return to the temperature view.
  - Hold for 3 seconds until 3 beeps to turn the device off.
  - Hold for 10 seconds until 3 long beeps to **factory reset**.

## Connecting to Free-Grilly Hub

Just navigate to the settings and enter the IP of your Free-Grilly Hub server! 
Once connected, all data will be synchronized. You can also configure the MQTT broker settings there to enable the Home Assistant Auto Discovery.

## Updating Firmware (OTA)

You can update to newer versions wirelessly:
1. Download the latest `.bin` release.
2. Access the device's web interface.
3. Go to the 'Update' page and upload the file.
4. Wait for the device to update, then turn it on again.

## Supported Probes

| Probe type     | ref °C | ref kOhm | ref beta | notes                                          |
|----------------|--------|----------|----------|------------------------------------------------|
| Grilleye Iris  | 25     | 100      | 4250     | The best probe you can use. Fast and accurate  |
| Ikea Fantast   | 25     | 230      | 4250     | Slow. Do not use for quick measurements        |
| Maverick ET733 | 25     | 200      | 4250     |                                                |
| Weber iGrill   | 25     | 100      | 3830     |                                                |

You can also add custom **NTC** probes via the settings if you know their Reference Temperature, Beta value, and Resistance. Check the [calculator spreadsheet](docs/probe_calculator.xlsx) for help.

## API Documentation

- API documentation is included in the [openapi.yaml file](docs/openapi.yaml).
- You can also view this [online](https://editor-next.swagger.io/?url=https://raw.githubusercontent.com/BigDi/free-grilly-hub-firmware/refs/heads/master/docs/openapi.yaml).

## Contributing

We welcome contributions! Please feel free to open issues or submit Pull Requests for bugs, features, or documentation improvements.
