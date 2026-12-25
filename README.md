

https://github.com/user-attachments/assets/cc526f2c-2389-4377-9310-c67662c4ce25

# ESP32 Factory Safety & Monitoring System

A real-time IoT safety monitoring prototype built with an **ESP32** microcontroller and **ThingSpeak** cloud telemetry. Designed for industrial/factory environments to provide instant on-site alerts alongside live remote monitoring and historical CSV data logging.

## Key Features
- **Gas Leakage Detection (MQ-2):** Continuously samples air quality. Calibrated clean-air baseline (~580–595) with an alert threshold of `1100` that triggers a local buzzer alarm and flashes a warning banner on the OLED display.
- **Restricted Area Motion Alert (PIR):** Monitors off-limits or hazardous zones and flags unauthorized movement in real time.
- **Environmental Monitoring (DHT11):** Tracks ambient factory floor temperature (°C) and humidity (%).
- **Local Dashboard (0.96" I2C OLED):** Updates every 1 second with live sensor readings and system status (`SAFE` / `ALERT!`).
- **Cloud Data Logging (ThingSpeak):** Uploads telemetry over 2.4 GHz Wi-Fi every 15 seconds for live remote graphs and downloadable CSV logs (`feeds.csv`).

## Hardware Components
| Component | Purpose |
| :--- | :--- |
| ESP32 Dev Module | Main microcontroller & Wi-Fi telemetry |
| MQ-2 Gas Sensor | Smoke / combustible gas leakage detection |
| DHT11 Sensor | Ambient temperature & humidity monitoring |
| PIR Motion Sensor | Restricted area movement detection |
| 0.96" SSD1306 I2C OLED (128x64) | Real-time local status display (`0x3C`) |
| Active Buzzer | Audible gas leakage alarm |

## Pin Connections (ESP32)
| Component | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| MQ-2 (`AO`) | `GPIO 34` | Analog input |
| DHT11 (`DATA`) | `GPIO 4` | Digital input |
| PIR (`OUT`) | `GPIO 27` | Digital input |
| Buzzer (`+`) | `GPIO 26` | Digital output |
| OLED (`SDA`) | `GPIO 21` | I2C Data |
| OLED (`SCL`) | `GPIO 22` | I2C Clock |

## Libraries Required (Arduino IDE)
- `WiFi.h` (built-in ESP32 core)
- `HTTPClient.h` (built-in ESP32 core)
- `Wire.h` (built-in)
- `Adafruit_GFX.h`
- `Adafruit_SSD1306.h`
- `DHT.h` (DHT sensor library)

## Setup Instructions
1. Open `factory_safety_monitor.ino` in Arduino IDE.
2. Select **ESP32 Dev Module** and your COM port.
3. Replace these three placeholders with your own credentials (use a **2.4 GHz** Wi-Fi network or hotspot):
   - `YOUR_WIFI_NAME`
   - `YOUR_WIFI_PASSWORD`
   - `YOUR_THINGSPEAK_WRITE_KEY`
4. Create a free ThingSpeak channel with 4 fields:
   - **Field 1:** `Gas_MQ2`
   - **Field 2:** `Temperature_C`
   - **Field 3:** `Humidity_pct`
   - **Field 4:** `Motion_PIR`
5. Upload the sketch and open the **Serial Monitor** at `115200` baud to verify `Wi-Fi Connected!` and `ThingSpeak HTTP 200` responses.

## Files Included
- `factory_safety_monitor.ino` — Sanitized ESP32 firmware
- `feeds.csv` — Exported ThingSpeak telemetry dataset
- Demo video & presentation slides (if uploaded or linked)
