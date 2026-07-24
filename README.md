# Cloud-Based IoT Device Management System

A scalable cloud-based IoT platform that enables real-time monitoring, remote device management, configurable alarms, and secure communication between ESP32 devices and a web dashboard.

---

## Overview

This project implements a complete IoT ecosystem where ESP32-based devices collect sensor data, communicate securely through MQTT, synchronize with Firebase Cloud, and provide users with a web interface for monitoring and controlling devices from anywhere.

The system supports real-time sensor visualization, cloud synchronization, configurable alarm thresholds, remote device control, and secure encrypted communication.

---

## Features

- 🌐 Cloud-connected IoT architecture
- 📡 Real-time communication using MQTT
- 🔒 Secure MQTT over TLS (MQTTS)
- ☁️ Firebase Realtime Database integration
- 📊 Live sensor monitoring
- ⚡ Remote device control
- 🚨 Configurable alarm thresholds
- 🔄 Automatic cloud synchronization
- 💾 Local EEPROM storage for persistent settings
- 📱 Responsive web dashboard
- 📈 Device status monitoring
- 🔁 Automatic reconnection after network failure

---

## System Architecture

```
+--------------------+
|    Web Dashboard   |
+---------+----------+
          |
          |
     Firebase Cloud
          |
          |
+---------+----------+
|    MQTT Broker     |
|   (HiveMQ Cloud)   |
+---------+----------+
          |
      MQTTS (TLS)
          |
+---------+----------+
|      ESP32         |
|                    |
|  Sensors           |
|  Relays            |
|  EEPROM            |
+--------------------+
```

---

## Technologies Used

### Hardware

- ESP32 Development Board
- DHT Temperature Sensor
- Soil Moisture Sensor
- Relay Module
- LEDs
- Push Buttons

### Software

- Arduino IDE
- C++
- HTML
- CSS
- JavaScript
- Firebase Realtime Database
- HiveMQ Cloud MQTT Broker
- MQTT Protocol
- TLS Encryption

---

## System Workflow

1. ESP32 connects to Wi-Fi.
2. A secure TLS connection is established with the MQTT broker.
3. Sensor readings are collected periodically.
4. Sensor data is published through MQTT.
5. Firebase synchronizes device information.
6. The web dashboard displays live sensor values.
7. Users can remotely:
   - Control devices
   - Modify alarm thresholds
   - Change reporting intervals
8. Updated configurations are stored in:
   - Firebase Cloud
   - ESP32 EEPROM
9. The ESP32 immediately applies the new configuration.

---

## Implemented Functionalities

### Sensor Monitoring

- Temperature
- Humidity
- Soil Moisture
- Device Status

---

### Remote Device Control

Users can remotely:

- Turn devices ON/OFF
- Update alarm thresholds
- Configure reporting intervals
- Monitor device connectivity

---

### Alarm System

The dashboard allows users to configure threshold values for each monitored sensor.

When a threshold is exceeded:

- Alarm is triggered
- Configuration is synchronized with Firebase
- ESP32 receives updated values immediately

---

### EEPROM Storage

Important configuration values are saved locally, including:

- Alarm thresholds
- Reporting interval
- Device configuration

This allows the ESP32 to restore its settings after a reboot without requiring user intervention.

---

### Secure Communication

The system uses:

- MQTT over TLS (MQTTS)
- Encrypted communication
- Secure cloud authentication

This prevents unauthorized access and protects transmitted sensor data.

---

## Firebase Data Structure

Example:

```json
{
  "devices": {
    "device01": {
      "temperature": 26.5,
      "humidity": 48,
      "soilMoisture": 62,
      "relay": true,
      "status": "Online",
      "alarms": {
        "temperature": 30,
        "soilMoisture": 20
      },
      "reportInterval": 10
    }
  }
}
```

---

## Future Improvements

- User authentication
- Multiple device management
- OTA firmware updates
- Device grouping
- Historical data visualization
- Push notifications
- Role-based access control
- Device provisioning
- Analytics dashboard
- Mobile application

---

## Learning Outcomes

Through this project, the following concepts were implemented:

- IoT system architecture
- MQTT messaging
- Secure MQTTS communication
- Firebase integration
- Cloud synchronization
- Embedded programming
- EEPROM management
- Real-time web applications
- Remote device management
- IoT security fundamentals

---

## Screenshots

### Dashboard

```
(Add dashboard screenshot here)
```

### Firebase Database

```
(Add Firebase screenshot here)
```

### ESP32 Hardware

```
(Add ESP32 setup image here)
```

---

## Author

**Carl Bedran**

Computer & Communication Engineer

Saint Joseph University of Beirut (USJ)

GitHub: https://github.com/CarlBedran2003

---

## License

This project is available for educational and research purposes.
