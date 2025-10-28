
---

## 📁 **3️⃣ final-integrated/README.md**

```markdown
# 🚀 Version 3 — Final Integrated System (GSM + Cloud + LCD)

This is the **final integrated version** of the Real-Time Machine Health Monitoring System.  
It combines **GSM alerts**, **ThingSpeak cloud upload**, and **LCD display** for complete real-time monitoring.

---

## ⚙️ Features
- Reads **Temperature**, **Vibration**, and **Voltage**  
- Displays data on **LCD**  
- Sends **SMS alerts** when thresholds are crossed  
- Uploads readings to **ThingSpeak Cloud** via ESP8266  
- Fully portable with **Li-ion battery power**

---

## 🧠 Components
| Component | Purpose |
|------------|----------|
| Arduino Uno | Main controller |
| DS18B20 | Temperature sensor |
| SW-420 | Vibration sensor |
| Voltage Divider | Voltage measurement |
| GSM Module (SIM800/900) | Sends SMS alerts |
| ESP8266 Wi-Fi Module | Sends data to ThingSpeak |
| LCD 16x2 (I2C) | Displays readings |
| Battery | Power source |

---

## 🔌 Connections
- DS18B20 → Pin 2  
- SW-420 → A0  
- Voltage Sensor → A1  
- GSM Module → SoftwareSerial Pins (4, 5)  
- ESP8266 → Serial Connection  
- LCD → SDA/SCL  
- Power → Li-ion Battery  

---

## 📡 Working Flow
1. Arduino reads all sensor data.  
2. Displays readings on LCD.  
3. Sends SMS alerts if parameters exceed limits.  
4. Uploads data to ThingSpeak for live tracking.

---

## 🚀 How to Run
1. Open `final-integrated.ino` in Arduino IDE or VS Code.  
2. Select **Board: Arduino Uno** and correct **Port**.  
3. Update GSM numbers and Wi-Fi credentials if needed.  
4. Upload and power the system.  
5. Observe:
   - LCD → real-time readings  
   - SMS → alerts on faults  
   - ThingSpeak → live data

---

## ✅ Output Example
docs\IIOT_PPT_.ppt