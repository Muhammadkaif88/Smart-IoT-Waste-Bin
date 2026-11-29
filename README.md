# Smart IoT Waste Bin

## Project Overview

The Smart IoT Waste Bin is an IoT-based waste management system designed to improve cleanliness and make municipal waste monitoring more efficient.

The system uses an ESP8266 microcontroller, two ultrasonic sensors, a servo motor, a relay module, and a crusher motor.

It provides touch-free automatic lid operation, real-time waste-level measurement, automatic waste-level alerts, and waste compression.

The Blynk IoT platform is used to monitor the bin remotely through a mobile or web dashboard.

## Main Features

1. **Touch-Free Automatic Lid:** The lid automatically opens when a person approaches the bin. No physical contact is required.
2. **Waste-Level Measurement:** A second ultrasonic sensor measures the amount of waste inside the bin.
3. **Real-Time IoT Monitoring:** Waste percentage and system status are displayed on the Blynk dashboard.
4. **80% Full Notification:** A notification is sent when the waste level reaches 80% (and resets when the level drops below 75%).
5. **Automatic Waste Crushing:** A relay activates the crusher motor for a programmed period when the bin reaches the threshold.
6. **Post-Crushing Measurement:** The system measures the waste level again after the crushing cycle.

## Working Principle

The first ultrasonic sensor detects a person within the configured detection distance (`20 cm` by default). The ESP8266 activates the servo motor to open the lid (`90°`). After the programmed delay (`3 seconds`), the lid closes automatically (`0°`).

The second ultrasonic sensor measures the distance between the top of the bin and the waste surface. The ESP8266 converts this distance into a waste percentage between `0%` and `100%` using the configured `EMPTY_DISTANCE` (`45.0 cm`) and `FULL_DISTANCE` (`5.0 cm`).

The waste percentage and other system information are sent to Blynk through Wi-Fi.

When the waste level reaches `80%`, the system sends a `bin_full` notification and activates the crusher motor through a relay. After the programmed crushing cycle (`8 seconds`), the motor stops and the waste level is measured again.

## Circuit & Wiring Diagram

![Smart IoT Waste Bin Wiring Diagram](smartwastebin-iot.png)

## Hardware & Pin Connections (Generic ESP8266 Module)

| Component | Pin Function | ESP8266 GPIO | NodeMCU Pin |
| :--- | :--- | :--- | :--- |
| Person Detection HC-SR04 | `TRIG` | GPIO 14 | `D5` |
| Person Detection HC-SR04 | `ECHO` | GPIO 12 | `D6` |
| Lid Servo Motor | Signal | GPIO 4 | `D2` |
| Waste Level HC-SR04 | `TRIG` | GPIO 5 | `D1` |
| Waste Level HC-SR04 | `ECHO` | GPIO 16 | `D0` |
| Crusher Relay Module | Control (`IN`) | GPIO 13 | `D7` |

## Blynk IoT Datastreams & Events

| Virtual Pin / Event | Data Type / Value | Description |
| :--- | :--- | :--- |
| `V0` | Integer (`0–100`) | Waste fill level percentage |
| `V1` | Integer (`0` / `1`) | Lid status (`0` = Closed, `1` = Open) |
| `V2` | Integer (`0` / `1`) | Crusher motor status (`0` = OFF, `1` = ON) |
| `V3` | Float (cm) | Raw distance from top sensor to waste surface |
| `V4` | String | Bin status (`"NORMAL"` or `"FULL"`) |
| `bin_full` (Event) | Notification | Alert triggered when waste reaches 80% |

## Setup & Installation

1. Install the **ESP8266 Board Package** in the Arduino IDE.
2. Install the required libraries:
   - `Blynk` (`BlynkSimpleEsp8266`)
   - `ESP8266WiFi`
   - `Servo`
3. Copy `secrets.example.h` to `secrets.h` in the same sketch folder and fill in your credentials:
   - `BLYNK_AUTH_TOKEN`
   - `BLYNK_TEMPLATE_ID`
   - `BLYNK_TEMPLATE_NAME`
   - `WIFI_SSID`
   - `WIFI_PASS`
4. Adjust `EMPTY_DISTANCE` and `FULL_DISTANCE` in `smartwastebinbhss_copy_.ino` to match your physical bin dimensions.
5. Select **Generic ESP8266 Module** (or your ESP8266 board) and upload `smartwastebinbhss_copy_.ino`.

## Repository Contents

- `smartwastebinbhss_copy_.ino` — Main ESP8266 firmware sketch
- `secrets.example.h` — Template for Wi-Fi and Blynk credentials (copy to `secrets.h`)
- `smartwastebin-iot.png` — System wiring diagram
- `Smart_IoT_Waste_Bin_Project_Document.docx` — Full project documentation

## Main Controller

- ESP8266 Generic Module
- Wi-Fi connectivity
- Blynk IoT integration

## Applications

- Municipal waste management
- Public places
- Schools and colleges
- Offices
- Smart city projects
