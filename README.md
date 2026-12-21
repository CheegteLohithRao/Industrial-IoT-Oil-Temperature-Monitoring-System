# Industrial IoT Oil Temperature Monitoring System

## Project Overview

The Industrial IoT Oil Temperature Monitoring System is an Industrial Internet of Things (IIoT) project focused on monitoring temperature data and making it available through remote monitoring and notification platforms.

The software implementation uses ESP32-based simulation, MQTT communication, Node-RED, ThingsBoard Community Edition and a Flutter mobile application.

## Project Implementations

The project includes two software monitoring implementations using a common ESP32 Wokwi simulation.

### Implementation A – Node-RED with ntfy

An MQTT-based monitoring implementation in which the simulated ESP32 publishes temperature telemetry to an MQTT broker. Node-RED processes the incoming data and integrates with ntfy for notification delivery.

### Implementation B – Node-RED with ThingsBoard CE and Flutter

An MQTT-based monitoring implementation in which Node-RED processes incoming telemetry and forwards the data to ThingsBoard Community Edition. A Flutter mobile application is used for mobile-based monitoring.

## Proposed Hardware Architecture

The proposed physical hardware architecture consists of:

- ESP32-based transmitter.
- PT100 temperature sensor.
- MAX31865 RTD interface.
- LoRa-based wireless communication.
- ESP32-based receiver.
- MQTT-based communication between the receiver and monitoring system.

The physical hardware implementation and LoRa communication have not yet been completed or tested. The current software implementations use simulated ESP32 temperature data.

## Repository Contents

The repository contains the following project resources:

| Directory | Contents |
|---|---|
| `01_Wokwi_Simulation/` | Common ESP32 Wokwi simulation files, including source code, circuit configuration and supporting files. |
| `02_Node_RED_Flows/Implementation_A/` | Node-RED flow export for the ntfy-based implementation. |
| `02_Node_RED_Flows/Implementation_B/` | Node-RED flow export for the ThingsBoard CE and Flutter implementation. |
| `04_ThingsBoard_Deployment/` | Docker Compose configuration for ThingsBoard Community Edition deployment. |
| `05_Flutter_Application/` | Flutter application source code, assets and Android project files. |

## MQTT Configuration

The Wokwi simulation uses an MQTT broker hosted on EMQX Cloud for communication between the simulated ESP32 and the Node-RED workflows.

For the intended physical hardware deployment, a locally hosted Mosquitto MQTT broker is planned instead of the cloud broker.

Broker credentials and other private configuration values should be supplied separately and must not be committed to the public repository.

## Implementation Status

The software simulation and monitoring components have been developed and used in the project demonstrations.

- ESP32 temperature simulation using Wokwi.
- MQTT telemetry communication.
- Node-RED integration with ntfy.
- Node-RED integration with ThingsBoard Community Edition.
- Flutter application integration with the ThingsBoard monitoring system.
- ThingsBoard deployment configuration using Docker Compose.

Physical sensor integration, LoRa transmitter and receiver implementation, and end-to-end physical hardware testing remain pending.

## Documentation

The detailed technical design and implementation documentation is maintained separately from this source-code repository.