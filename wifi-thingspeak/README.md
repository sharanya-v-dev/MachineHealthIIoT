# 🌐 Version 2 — Wi-Fi Integration with ThingSpeak Cloud

This version adds **cloud connectivity** to the monitoring system.  
Using the **ESP8266 module**, it uploads temperature, vibration, and voltage data to **ThingSpeak** for live visualization.

---

## ⚙️ Features
- Sends data to **ThingSpeak Cloud**  
- Updates **Field 1 – Temperature**, **Field 2 – Vibration**, **Field 3 – Voltage**  
- Provides continuous monitoring via dashboard graphs  

---

## 🧠 Components
| Component | Purpose |
|------------|----------|
| Arduino Uno | Controller |
| ESP8266 Wi-Fi Module | Cloud connection |
| DS18B20 | Temperature measurement |
| SW-420 | Vibration sensor |
| Voltage Divider | Voltage detection |
| LCD (I2C) | Display |
| Battery | Power source |

---

## 🔌 Connections
- Arduino TX/RX ↔ ESP8266 RX/TX (use voltage divider on TX)  
- DS18B20 → Pin 2  
- SW-420 → A0  
- Voltage Sensor → A1  
- LCD → SDA/SCL  

---

## 🌐 ThingSpeak Setup
1. Create an account at [ThingSpeak](https://thingspeak.com/).  
2. Create a new channel with **3 fields**.  
3. Copy your **Write API Key** into:
   ```cpp
   const char* myWriteAPIKey = "YOUR_API_KEY";

Run the setup — data updates every 5 seconds.

### 🚀 How to Run

Open wifi-thingspeak.ino in Arduino IDE or VS Code.

Enter your Wi-Fi credentials:

const char* connectSsid = "Your_WiFi_Name";
const char* connectPassword = "Your_Password";


Upload to ESP8266 (via Arduino Uno as programmer).

Open Serial Monitor and confirm data transmission.