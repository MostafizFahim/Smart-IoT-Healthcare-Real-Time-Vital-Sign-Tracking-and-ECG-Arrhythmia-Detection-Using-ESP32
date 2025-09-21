# Smart IoT Healthcare: Real-Time Vital Sign Tracking and ECG Arrhythmia Detection

This project presents an **IoT-based Smart Patient Health Monitoring System** developed using the **ESP32 Dev Kit**.  
It integrates multiple biomedical sensors and provides **real-time monitoring, cloud synchronization, and arrhythmia detection**.

---

## 📖 Project Overview
The system monitors the following vital signs:
- **Heart Rate & SpO2** (MAX30102)
- **ECG Signals** (AD8232)
- **Body Temperature** (DS18B20)
- **Ambient Temperature & Humidity** (DHT11)

Data is:
- Displayed on an **OLED display (SSD1306)**.
- Uploaded to **Firebase Realtime Database** for historical analysis.
- Sent to **ThingSpeak** for real-time visualization.
- Shown on a **mobile-responsive ESP32-hosted web interface**.
- Processed with a **lightweight arrhythmia detection algorithm** on the ESP32.

---

## 🏗 System Architecture
![System Architecture](read_me_image/system_architect1.jpeg)

---

## ⚡ Prototype Setup
![Prototype Setup](read_me_image/prototype_setup.jpeg)  
Prototype implementation using ESP32, MAX30102, AD8232, DS18B20, and DHT11 sensors.

---

## 🔬 Sensor Modules
![Sensor Module](read_me_image/sensor.jpeg)  
Biomedical sensors integrated with ESP32 for real-time monitoring.

---

## ☁ Cloud Integration
- **Firebase Realtime Database** – Historical data storage and retrieval.  
  ![Firebase](read_me_image/firebase.png)

- **ThingSpeak** – Real-time data visualization.  
  ![ThingSpeak](read_me_image/think_speak.png)

---

## 🌐 Web Interface
![Web Interface](read_me_image/web_interface.png)  
Mobile-responsive ESP32-hosted dashboard showing real-time vitals and ECG plots.

### 📱 Mobile View
- Mobile Dashboard – Live vitals and ECG:  
  ![Mobile View 1](read_me_image/mobile1.jpeg)  

- Mobile Dashboard – Historical records:  
  ![Mobile View 2](read_me_image/mobile2.jpeg)

---

## ✅ Key Features
- Real-time **multi-sensor health monitoring**.
- **Dual cloud synchronization**: Firebase + ThingSpeak.
- **On-device ECG arrhythmia detection**.
- Compact, **cost-effective design**.
- **Mobile-responsive web dashboard** for remote access.

---

## 📊 Results
- Cloud synchronization latency: **~10–15s**.  
- Local dashboard refresh rate: **1–2s**.  
- Arrhythmia detection: **Successfully flagged irregular ECG segments**.  
- System accuracy validated against medical devices with **<3% error**.

---

## 🚀 Future Work
- Integration of **advanced AI models** for ECG classification.  
- Addition of new sensors (blood pressure, respiration, fall detection).  
- **Battery power optimization** for portable use.  
- **MQTT/LoRa connectivity** for rural healthcare scenarios.  
- Large-scale **clinical validation**.

---

## 👨‍💻 Authors
- Mostafizur Rahman Fahim  
- Asadut Jaman  
- Naeema Jannat  
- Sayeda Fatema Nimu  
- Amrita Dewanjee  

---

## 📚 References
See full paper: *Smart IoT Healthcare: Real-Time Vital Sign Tracking and ECG Arrhythmia Detection Using ESP32*.

