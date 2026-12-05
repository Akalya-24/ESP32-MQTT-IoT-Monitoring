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
