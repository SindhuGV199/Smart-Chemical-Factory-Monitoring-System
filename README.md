# Smart Chemical Factory Monitoring System

## Overview

The Smart Chemical Factory Monitoring System is an IoT-based project designed to monitor environmental conditions and safety parameters in a chemical factory in real time.

The system uses an ESP32 microcontroller integrated with multiple sensors to monitor temperature, humidity, gas levels, and tank levels. Sensor data is transmitted using the MQTT protocol and visualized through a Node-RED dashboard.

The system also supports remote LED control, LCD display updates, and automated alerts to help improve industrial safety and monitoring.

## Objectives

- Monitor temperature and humidity inside the factory.
- Detect gas levels to identify potentially unsafe conditions.
- Monitor tank levels using an ultrasonic sensor.
- Enable remote control of LEDs through a Node-RED dashboard.
- Display sensor information using an I2C LCD.
- Provide real-time monitoring through MQTT communication.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| MQ-8 Gas Sensor | Hydrogen gas detection |
| DHT11 Sensor | Temperature and humidity monitoring |
| Ultrasonic Sensor (HC-SR04) | Tank-level monitoring |
| Red LED | Gas-level warning indication |
| Green LED | Normal status indication |
| Yellow LED | Warning indication |
| White LED | Tank-level indication |
| I2C LCD | Display sensor information |
| Breadboard and Jumper Wires | Circuit connections |

## Technologies Used

- Arduino IDE
- Embedded C/C++
- ESP32
- Node-RED
- MQTT Protocol
- EMQX MQTT Broker
- Node-RED Dashboard 2

## System Architecture

1. Sensors collect temperature, humidity, gas, and tank-level data.
2. ESP32 reads and processes the sensor values.
3. Sensor readings are published to MQTT topics.
4. EMQX MQTT Broker handles communication between ESP32 and Node-RED.
5. Node-RED subscribes to MQTT topics and processes incoming data.
6. The Node-RED dashboard displays real-time sensor readings.
7. Users can remotely control LEDs and send messages to the LCD through the dashboard.

## MQTT Topics

| Topic | Function |
|---|---|
| `team3/factory/temperature` | Publishes temperature |
| `team3/factory/humidity` | Publishes humidity |
| `team3/factory/distance` | Publishes ultrasonic distance |
| `team3/factory/gas` | Publishes gas sensor readings |
| `team3/factory/LED` | Receives LED control commands |
| `team3/factory/lcd` | Receives LCD display messages |

## Key Features

- Real-time temperature and humidity monitoring.
- Hydrogen gas-level monitoring using MQ-8.
- Ultrasonic-based tank-level monitoring.
- MQTT-based wireless communication.
- Interactive Node-RED dashboard.
- Remote LED control.
- LCD display integration.
- Automated alerts for abnormal sensor conditions.

## Project Structure

```text
Smart-Chemical-Factory-Monitoring/
│
├── Arduino_source_code/
│   └── Arduino_source_code.ino
│
├── NODE-RED/
│   └── flows.json
│
├── Images/
│   ├── Connection.png
│   └── Dashboard.png
│
└── README.md
```

## How to Run the Project

1. Install Arduino IDE.
2. Install the required ESP32 board package and libraries.
3. Open the `Arduino_souce_code.ino` file.
4. Configure your Wi-Fi credentials.
5. Configure the MQTT broker settings.
6. Upload the code to the ESP32.
7. Import `flows.json` into Node-RED.
8. Configure the MQTT broker connection.
9. Deploy the Node-RED flow.
10. Open the dashboard to monitor sensor readings and control the system.

## Future Enhancements

- Cloud-based sensor data storage.
- Historical data analysis and visualization.
- Improved gas detection and calibration.
- Additional industrial safety sensors.
- Advanced notification and monitoring features.

## Author

**Sindhu G V**

Final Year Computer Science and Engineering Student

---

*Developed as an IoT-based industrial monitoring project using ESP32, MQTT, and Node-RED.*
