# ESP32 Telegram Sensor Alert System with Cooldown

## 📌 Project Overview

The **ESP32 Telegram Sensor Alert System** is an IoT-based monitoring project that detects abnormal temperature conditions and sends instant notifications to a Telegram account.

An ESP32 microcontroller reads temperature data from a DHT22 sensor. When the temperature exceeds a predefined threshold, the system automatically sends an alert message through the Telegram Bot API.

A cooldown mechanism prevents repeated notifications, making the alert system more efficient and reducing unnecessary messages.

## 🎯 Project Objectives

- Monitor temperature continuously using a DHT22 sensor.
- Detect temperature values above a predefined threshold.
- Send instant Telegram notifications.
- Implement a cooldown timer to prevent notification spam.
- Understand ESP32 Wi-Fi and HTTP communication.
- Develop a practical IoT-based monitoring solution.

## 🛠️ Components Required

| Component | Quantity |
|---|---:|
| ESP32 Development Board | 1 |
| DHT22 Temperature Sensor | 1 |
| Jumper Wires | As required |

### Software and Platforms
- Wokwi Simulator
- Arduino IDE
- Telegram Application
- Telegram Bot API

### Libraries
- DHT Sensor Library
- Adafruit Unified Sensor
- WiFi
- HTTPClient
- WiFiClientSecure

## 🔌 Circuit Connections

### ESP32 to DHT22

| DHT22 Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| DATA | GPIO 15 |
| NC | Not Connected |
| GND | GND |

## ⚙️ Working Principle

1. The ESP32 connects to the Wi-Fi network.
2. The DHT22 sensor measures the surrounding temperature.
3. The ESP32 reads the temperature value.
4. The measured temperature is compared with the predefined threshold.
5. If the temperature exceeds 35°C, the ESP32 sends an alert through Telegram.
6. A cooldown timer prevents repeated notifications for 60 seconds.
7. If the temperature returns to normal, the alert state is reset.
8. The system continues monitoring continuously.

## 📱 Telegram Bot Setup

1. Open Telegram.
2. Search for @BotFather.
3. Create a new bot using `/newbot`.
4. Copy the generated bot token.
5. Start a conversation with your newly created bot.
6. Obtain your Telegram Chat ID using the Telegram Bot API.
7. Add the bot token and Chat ID to the ESP32 program.

**Important:** Never publish your Telegram bot token or Chat ID in a public repository.

## 💻 Project Configuration

1. Create an ESP32 project in Wokwi.
2. Add the DHT22 sensor.
3. Connect the sensor to GPIO 15.
4. Add the required libraries.
5. Configure your Telegram bot token and Chat ID.
6. Set the temperature threshold to 35°C.
7. Set the cooldown duration to 60 seconds.
8. Start the simulation.
9. Monitor the sensor readings using the Serial Monitor.
10. Verify Telegram notifications on your phone.

## ⏱️ Cooldown Mechanism

The cooldown mechanism uses the ESP32 `millis()` function to track elapsed time.

| Condition | System Action |
|---|---|
| Temperature below 35°C | Normal monitoring |
| Temperature exceeds 35°C | Send Telegram alert |
| Temperature remains high within 60 seconds | Suppress notification |
| 60 seconds elapsed and temperature remains high | Send another alert |
| Temperature returns to normal | Reset alert state |

## 📊 Expected Output

**Serial Monitor:**
```text
Connecting to WiFi...
WiFi Connected!
Temperature: 30.0 C
Temperature is normal.

Temperature: 37.0 C
Telegram response: 200
Alert notification sent!

Temperature: 38.0 C
Cooldown active. No new alert.
```

**Telegram Notification:**
```text
⚠️ TEMPERATURE ALERT

Temperature is 37.0°C.

Threshold exceeded!

Please check the environment.
```

## 🚀 Applications

- Industrial temperature monitoring
- Smart home monitoring
- Server room temperature alerts
- Greenhouse monitoring
- Equipment overheating detection
- IoT-based safety systems

## 🔮 Future Improvements

- Add humidity monitoring.
- Support multiple sensor inputs.
- Send low-temperature alerts.
- Create a web-based monitoring dashboard.
- Store sensor readings in a cloud database.
- Add relay-based automatic cooling control.
- Support configurable alert thresholds.

## 🔐 Security Note

This is an educational prototype. The demonstration code uses `setInsecure()` for HTTPS, which skips certificate verification. For production, validate the server certificate and securely store bot credentials.

## 👨‍💻 Project Outcome

Successfully developed an ESP32-based IoT notification system that monitors temperature conditions and sends Telegram alerts when a threshold is exceeded, with a cooldown mechanism to avoid notification spam.

**Technologies:** ESP32 | DHT22 | Embedded C++ | IoT | Telegram Bot API | Wi-Fi | HTTP | Wokwi
