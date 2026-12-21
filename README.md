# Industrial IoT Oil Temperature Monitoring System

## Project Overview

The Industrial IoT Oil Temperature Monitoring System is a project focused on developing an IoT-based approach for monitoring industrial oil temperature and communicating temperature data to monitoring and notification platforms.

The project explores ESP32-based temperature monitoring, MQTT communication, Node-RED integration and mobile-based monitoring.

## Project Implementations

Two software implementation approaches are considered:

### Implementation A – Node-RED with ntfy

An MQTT-based monitoring approach using Node-RED for processing incoming temperature data and ntfy for delivering notifications.

### Implementation B – Node-RED with ThingsBoard CE and Flutter

An MQTT-based monitoring approach using Node-RED, ThingsBoard Community Edition and a Flutter mobile application for monitoring temperature data.

## Proposed Hardware Architecture

The proposed hardware architecture consists of:

- ESP32 microcontroller-based transmitter.
- PT100 temperature sensor.
- MAX31865 RTD interface.
- LoRa-based wireless communication.
- ESP32-based receiver.
- MQTT-based data communication to the monitoring system.

Physical hardware implementation and LoRa communication testing have not been completed.

## Repository Organisation

This repository is intended to contain the following project resources:

- Wokwi simulation files.
- ESP32 simulation source code.
- Node-RED flow exports.
- MQTT configuration references.
- ThingsBoard deployment configuration.
- Flutter application resources.
- Proposed hardware design drawings.
- Software demonstration screenshots.
- Technical project documentation.

## Implementation Status

The repository currently contains the initial directory and file structure.

Actual source code, Node-RED flow exports, deployment configurations, application resources and supporting project artifacts will be added as they become available and are verified.

The presence of a directory or placeholder file does not indicate that the corresponding implementation has been completed or tested.

## Documentation

The technical design and implementation details will be documented separately as project documentation becomes available.