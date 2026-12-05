# ESP32 MQTT IoT Monitoring System
ESP32 based IoT monitoring system using LDR sensor, WiFi and MQTT with offline data buffering.

## Project Description
This project monitors light intensity using an LDR sensor connected to an ESP32. Sensor readings are transmitted to an MQTT broker over Wi-Fi.

The system also includes an offline buffering mechanism to temporarily store sensor readings when the network is unavailable.

## Components Used
- ESP32
- LDR Sensor Module
- Wokwi Simulator

## Technologies Used
- Arduino C++
- Wi-Fi
- MQTT Protocol
- PubSubClient Library
  
## Web Dashboard

A web-based dashboard displays real-time LDR sensor readings received through MQTT over WebSocket.

- Displays live light intensity values.
- Shows MQTT connection status.
- Displays the last updated time.
- Hosted using GitHub Pages.

## Dashboard URL:
https://akalya-24.github.io/ESP32-MQTT-IoT-Monitoring/dashboard/

## Pin Connections

## LDR Module  -   ESP32  
- VCC            -    3V3 
- GND            -    GND  
- A0             -  GPIO 34 
- D0             -Not connected 

## MQTT Configuration
- Broker: broker.hivemq.com
- Port: 1883
- Topic: akalya/level3/esp32/ldr

## Features
- Reads light intensity using an LDR sensor.
- Connects to Wi-Fi.
- Publishes sensor readings using MQTT.
- Reconnects when the network connection is unavailable.
- Buffers readings temporarily while offline.
- Publishes buffered readings after reconnection.

## Project Evidence
Screenshots of the circuit, serial monitor output, and MQTT received messages are included in the repository.

## Library Required
PubSubClient

## Simulation
Developed and tested using Wokwi ESP32 Simulator.

## Power Considerations
- The ESP32 is powered through USB in the Wokwi simulation.
- In a physical setup, a regulated USB 5V supply can power the ESP32 development board.
- The LDR sensor circuit uses the ESP32's 3.3V supply.

## Reliability
- Wi-Fi reconnection is attempted when the connection is lost.
- MQTT reconnection is handled automatically.
- Sensor readings are temporarily stored in an offline buffer when MQTT is unavailable.
- The buffer can store up to 20 readings. When full, the oldest reading is discarded.
- Buffered readings are published after the connection is restored.

## Security Considerations
- Wokwi-GUEST is used for simulation.
- No private Wi-Fi passwords or API keys are included in the public project.
- The public HiveMQ broker is used without private authentication.
- The ESP32 MQTT connection uses unencrypted MQTT, so this setup is intended for demonstration and learning.

## Testing Evidence
- Reliability test screenshot: `Reliability_Test.png`
- MQTT messages were successfully received through the HiveMQ broker.
