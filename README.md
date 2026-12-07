# IoT-Based Smart GPS Tracking Bracelet Using KiwisIoT

## About the Project

The **IoT-Based Smart GPS Tracking Bracelet Using KiwisIoT** is a wearable GPS tracking project designed to collect geographical location information and transmit it to an online dashboard.

This project uses an ESP8266 NodeMCU and a NEO-6M GPS module to obtain the current latitude and longitude. The ESP8266 processes the GPS data and sends the location to the KiwisIoT cloud platform through a Wi-Fi connection.

The received GPS coordinates can be monitored remotely through the KiwisIoT dashboard, making this project a simple prototype for wearable location tracking.

## Features

- GPS-based location tracking.
- Wearable bracelet-style design.
- ESP8266 Wi-Fi connectivity.
- NEO-6M GPS module integration.
- Remote location monitoring through KiwisIoT.
- Automatic GPS data transmission every 5 seconds.
- GPS location validity checking.
- Combined latitude and longitude transmission through one channel.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP8266 NodeMCU | Main controller and Wi-Fi communication |
| NEO-6M GPS Module | Receives GPS location information |
| GPS Antenna | Receives satellite signals |
| USB or regulated power supply | Powers the system |
| Jumper Wires | Hardware connections |
| Bracelet Enclosure | Wearable prototype housing |

## Software and Libraries

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Library
- TinyGPSPlus Library
- SoftwareSerial Library
- ESP8266WiFi Library

## Circuit Connections

The NEO-6M GPS module communicates with the ESP8266 NodeMCU using serial communication.

| NEO-6M GPS Module | ESP8266 NodeMCU |
|---|---|
| TX | D5 |
| RX | D6 |
| GND | GND |
| VCC | Suitable module power input |

**Important:** Connect the GPS module's TX output to the ESP8266's 3.3V-compatible input. Do not apply a 5V signal directly to ESP8266 GPIO pins. Check the power requirements of your particular GPS breakout board before connecting it.

## KiwisIoT Dashboard Configuration

Open the KiwisIoT platform:

https://kiwisiot.in/login

Log in to your account and create a new project or open an existing project.

Create a dashboard for the Smart GPS Tracking Bracelet and configure **Channel ID 0** to receive the GPS coordinate string.

The project sends latitude and longitude together in a single data value.

Example:

```text
10.790500,78.704700
```

The dashboard receives this combined coordinate string through Channel 0. A map visualization can be added separately if the selected dashboard component supports parsing latitude and longitude values.

## GPS Configuration

The GPS module uses the following configuration:

| Setting | Value |
|---|---|
| GPS Module | NEO-6M |
| GPS Baud Rate | 9600 |
| GPS RX Pin | D5 |
| GPS TX Pin | D6 |
| Serial Monitor Baud Rate | 115200 |
| Data Transmission Interval | 5000 milliseconds |
| GPS Maximum Data Age | 5000 milliseconds |
| KiwisIoT Channel | 0 |

## How It Works

When the system is powered ON, the ESP8266 initializes the GPS serial communication and starts the KiwisIoT connection.

The NEO-6M GPS module receives satellite signals and calculates the geographical position.

The TinyGPSPlus library processes the incoming GPS data and extracts the latitude and longitude values.

The ESP8266 checks whether the GPS location is valid and whether the location data is recent.

If valid GPS coordinates are available, the ESP8266 combines latitude and longitude into one string.

The resulting GPS data is sent to KiwisIoT through Channel 0 using:

```cpp
kiwisiot.send("0", gpsData);
```

The system repeats this process every five seconds. If a valid GPS location is not available, the device displays a waiting message in the Serial Monitor instead of sending an invalid location.

## Arduino Code

The complete Arduino code used for this project is available in the project tutorial:

[Smart GPS Tracking Bracelet Using KiwisIoT – Hackster.io](https://www.hackster.io/kirusokumar/iot-based-smart-gps-tracking-bracelet-using-kiwisiot-1a003a)

## Applications

- Wearable GPS tracking prototypes.
- Personal location monitoring demonstrations.
- Outdoor location tracking experiments.
- IoT-based asset tracking prototypes.
- GPS-based location monitoring systems.

## Future Improvements

- Live map visualization.
- GPS location history.
- Multiple wearable device monitoring.
- Additional communication options for areas without Wi-Fi.
- Battery-level monitoring.
- Improved wearable enclosure and power management.

## Limitations and Safety

This project is an educational GPS tracking prototype and is not a certified emergency tracking or personal safety device.

GPS reception may be weak indoors, underground, or in areas surrounded by tall buildings. Location transmission also depends on an available Wi-Fi or internet connection.

Location data should only be collected and shared with the user's knowledge and consent. A wearable version should use a properly protected battery, suitable charging circuitry, and a secure enclosure.

## Project Tutorial

Read the complete project tutorial on Hackster.io:

[IoT-Based Smart GPS Tracking Bracelet Using KiwisIoT](https://www.hackster.io/kirusokumar/iot-based-smart-gps-tracking-bracelet-using-kiwisiot-1a003a)

## Explore KiwisIoT

**KiwisIoT Website:** https://kiwisiot.in/

**KiwisIoT Login:** https://kiwisiot.in/login

**KiwisIoT Projects Repository:** https://github.com/Kiwistron/KiwisIoT-Projects/tree/main

**ESP8266 Code Upload Guide:** https://kiwisiot.in/blog/how-to-upload-code-in-esp8266-2

---

If you find this project useful, explore the KiwisIoT platform and try building your own IoT applications.

**Developed using ESP8266, NEO-6M GPS, and KiwisIoT.**