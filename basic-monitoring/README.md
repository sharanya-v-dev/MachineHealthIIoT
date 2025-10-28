# 🧩 Version 1 — Basic Machine Health Monitoring

This is the **first prototype** of the IoT-based machine health monitoring system.  
It reads **temperature** and **vibration** values and displays real-time data on the **LCD** and **Serial Monitor**.

---

## ⚙️ Features
- Reads **temperature** using DS18B20 sensor  
- Detects **vibration** using SW-420 sensor  
- Displays data on **I2C LCD (16x2)** and Serial Monitor  
- Shows machine status: **Normal**, **Risky**, or **Faulty**

---

## 🧠 Components
| Component | Purpose |
|------------|----------|
| Arduino Uno | Main microcontroller |
| DS18B20 | Temperature sensor |
| SW-420 | Vibration sensor |
| LCD 16x2 (I2C) | Output display |
| Battery | Power source |

---

## 🔌 Connections
- DS18B20 → Digital Pin **2**  
- SW-420 → Analog Pin **A0**  
- LCD (I2C) → **SDA/SCL**  
- Power → Battery or USB  

---

## 🚀 How to Run
1. Open `basic-monitoring.ino` in Arduino IDE or VS Code.  
2. Select **Board: Arduino Uno** and correct **Port**.  
3. Upload the code.  
4. Open Serial Monitor (9600 baud) to view live readings.  
5. Observe LCD for machine status updates.

---

## ✅ Output Example
docs\IIOT_PPT_.ppt
