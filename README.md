# 💡 Real-Time Machine Health Monitoring Using IoT

This project provides an **Industrial IoT-based system** for real-time monitoring of machine health in a **pharmaceutical manufacturing environment**.  
By continuously tracking parameters such as **temperature, vibration, and voltage**, the system detects potential machine faults early and sends alerts via **GSM and Cloud (ThingSpeak)** — enabling predictive maintenance and preventing downtime.

---

## 🎯 Objective

- To monitor the **temperature, vibration, and voltage** of industrial machines in real time.  
- To **detect abnormal behavior** and alert supervisors through **SMS and IoT dashboard**.  
- To **visualize sensor data** using **ThingSpeak cloud platform** for remote monitoring.  
- To ensure **timely maintenance** and minimize machine failure or production loss.  

---

## 🧠 System Overview

The system uses:
- **Arduino Uno** as the main controller  
- **Temperature Sensor (DS18B20)** for monitoring heat  
- **Vibration Sensor (SW-420)** to detect abnormal mechanical vibration  
- **Voltage Divider Sensor** to track input voltage  
- **GSM Module (SIM800/900)** to send SMS alerts  
- **ESP8266 Wi-Fi Module** to send data to the **ThingSpeak Cloud**  
- **16x2 LCD Display** to show real-time sensor readings  
- Powered by a **rechargeable Li-ion battery** for portability  

---

## 🧩 Project Architecture
IoT_Project\diagrams\Block_Diagram.png

Sensors → Arduino Uno → (1) LCD Display
(2) GSM Module → SMS Alerts
(3) ESP8266 → ThingSpeak Cloud


**Real-Time Data Flow:**
1. Sensors read machine parameters.  
2. Arduino processes the data and compares it to thresholds.  
3. Alerts are triggered via GSM when critical levels are reached.  
4. Data is uploaded to ThingSpeak for visualization and analysis.  

---

## ⚙️ Hardware Components

| Component   | Description |
|------------ |-------------|
| Arduino Uno | Microcontroller for data processing |
| DS18B20     | Temperature sensor |
| SW-420      | Vibration detection sensor |
| Voltage Divider Circuit | Monitors input voltage |
| GSM Module (SIM800/900) | Sends SMS alerts for faults |
| ESP8266 Wi-Fi Module    | Uploads sensor data to ThingSpeak |
| LCD 16x2 (I2C)          | Displays sensor readings |
| Li-ion Battery (3.7 V / 7.4 V) | Power supply for portable operation |

---

## 🧱 Folder Structure

IOT_PROJECT/
├── basic-monitoring/ # Version 1: LCD + Temperature + Vibration
│ ├── basic-monitoring.ino
│ └── README.md
├── wifi-thingspeak/ # Version 2: Wi-Fi + Cloud upload
│ ├── wifi-thingspeak.ino
│ └── README.md
├── final-integrated/ # Version 3: Full System Integration
│ ├── final-integrated.ino
│ └── README.md
├── docs/ # Reports & Presentations
│ ├── Final_Report.pdf
│ ├── Project_Presentation.pptx
│ ├── IEEE PAPERS ├── .pdf files    
│ ├── Instructions.pdf
├── diagrams/ # Circuit and System Diagrams
│ ├── Block_Diagram.png
│ ├── Use_Case_Diagram.png
│ ├── Data_Flow_Diagram.png
│ └── Hardware_Setup.jpg
├── publications/ # Research Publication and Certificate
│ ├── Research_Paper_IJCRT.pdf
│ └── IJCRT_Certificate.pdf
├── LICENSE
└── README.md


## 🖥️ Software & Cloud Setup
diagrams\Block_Diagram.png

### 🔹 Arduino IDE
- Install the following libraries:
  - `OneWire.h`
  - `DallasTemperature.h`
  - `LiquidCrystal_I2C.h`
  - `SoftwareSerial.h`
- Select **Board: Arduino Uno** and **Port** under Tools.
- Verify and upload each `.ino` file.

### 🔹 ThingSpeak Cloud Setup
1. Create an account at [ThingSpeak](https://thingspeak.com/).  
2. Create a new channel with 3 fields:  
   - **Field 1:** Temperature  
   - **Field 2:** Vibration Level  
   - **Field 3:** Voltage  
3. Copy the **Write API Key** and paste it into your `wifi-thingspeak.ino` or `final-integrated.ino`.  
4. Upload and view live data on your dashboard.

## 🚀 How to Run the Project

1. Clone this repository:
   ```bash
   git clone https://github.com/<your-username>/IOT_PROJECT.git

Open the .ino file in VS Code or Arduino IDE.

Upload the code to Arduino Uno.

Connect the sensors and modules as per circuit diagram.

Power using a Li-ion battery.

Observe:

LCD shows real-time values.

SMS alerts on threshold breach.

ThingSpeak updates online charts.

---

## 📊 Parameter Thresholds

| Parameter       |   Normal Range | Risky        | Faulty / Alert |
|---------------- |--------------  |------------- |----------------|
| Temperature     | ≤ 40 °C        | > 40 °C      | (SMS alert)    |
| Vibration (ADC) | 852 – 1000     | 600 – 851    | < 600          |
| Voltage         | < 5 V          | ≥ 5 V        | Triggers alert |
____________________________________________________________________

### 📊 Results Summary

Real-time readings of temperature, vibration, and voltage displayed on LCD.

Automatic SMS alerts triggered for risky/faulty machine states.

Data successfully uploaded to ThingSpeak for continuous monitoring.

System demonstrated reliable, low-cost predictive maintenance support

### 🧾 Documentation & Publications

📂 docs/

Final Report

Presentation Slides

Instruction Manual

📂 publications/

📄 Research Paper (IJCRT)

🏅 IJCRT Publication Certificate

🏆 This project was published in IJCRT (International Journal of Creative Research Thoughts)
under the title “Real-Time Monitoring of Machine Health in Pharmaceutical Industries using IoT.”
> 🏆 This project was successfully **submitted to KSCST (Karnataka State Council for Science and Technology)** under the student project program.  
> For privacy reasons, the official KSCST report containing personal information is **not included in this repository**.


## 🧑‍💻 Contributors

This project was collaboratively developed by a team of four members, each contributing to all stages — research, hardware setup, coding, documentation, and testing.

| Name             | Contribution                                                       |
|------|-----------|--------------------------------------------------------------------
| **Sharanya V**   | IoT integration, testing, and documentation,coding |
| **Rakshitha A**  | Hardware interfacing, data collection, and implementation,coding |
| **Meghana D**    | Cloud setup (ThingSpeak), GSM integration, and testing |
| **Rohitha K N**  | Report preparation, presentation, and design support |

## 🪪 License & Usage Terms

This project, including its code, documentation, and design files, is the intellectual property of  
**Sharanya V, Rakshitha A, Meghana D, and Rohitha K N**.

> © 2025 — All Rights Reserved.  
> This repository is shared publicly **for educational and portfolio purposes only**.  
> Unauthorized copying, redistribution, or commercial use of the code or documentation  
> in any form is **strictly prohibited** without prior written permission from the authors.
