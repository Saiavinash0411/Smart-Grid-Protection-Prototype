# Smart-Grid-Protection-Prototype
IoT Based Smart Grid Monitering and Protection Using Arduino uno R3 and Esp8266 with Webpage.
# Protection and Monitoring of Smart Grids with IoT

## 📄 Project Overview
This project is an IoT-based system designed to protect electrical grids and loads from common electrical faults. It continually monitors **Voltage**, **Current**, and **Power** parameters. If a fault is detected (such as overvoltage or overload), the system automatically isolates the load to prevent damage and alerts the user via a web interface.

## ⚡ Key Features
* **Real-Time Monitoring:** Displays Voltage (V), Current (A), and Power (W) on a webpage.
* **Fault Detection:** Automatically detects:
    * **Overvoltage:** (> 230V).
    * **Undervoltage:** (< 100V).
    * **Overload:** (> 100W).
* **Automatic Protection:** Tripping mechanism using a Relay to disconnect the load during faults.
* **IoT Connectivity:** Uses NodeMCU ESP8266 to transmit data wirelessly to a web server.

## 🛠️ Hardware Components
* **Controller:** Arduino Uno R3
* **WiFi Module:** NodeMCU ESP8266
* **Voltage Sensor:** ZMPT101B
* **Current Sensor:** ACS712
* **Protection:** 5V Relay Module & Buzzer
* **Power:** 12V SMPS / Adapter

## 🔌 Pin Connections (Arduino Uno)
| Component | Arduino Pin | Description |
| :--- | :--- | :--- |
| **Voltage Sensor (ZMPT101B)** | A0 | Analog Voltage Input |
| **Current Sensor (ACS712)** | A1 | Analog Current Input |
| **ESP8266 (RX/TX)** | Pins 2 & 3 | Software Serial Communication |
| **Buzzer/Relay** | Pin 12 | Fault Trigger Output |

## 📊 Results
The system successfully trips the relay and sounds the buzzer when:
* Voltage drops below 100V (Undervoltage).
* Power consumption exceeds 100W (Overload).
* Voltage exceeds 230V (Overvoltage).
