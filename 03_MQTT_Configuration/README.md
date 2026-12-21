# MQTT Communication Configuration

## Overview

This directory is intended to contain supporting MQTT communication configuration references associated with the Industrial IoT Oil Temperature Monitoring System.

MQTT is used as the messaging protocol for transferring temperature data between the ESP32 simulation and the software monitoring components.

## Wokwi Simulation Environment

The Wokwi simulation implementation uses the EMQX Cloud MQTT broker for communication between the simulated ESP32 environment and the Node-RED software environment.

EMQX Cloud was selected because the online Wokwi simulation environment cannot directly access a locally hosted MQTT broker on the user's computer.

## Intended Physical Deployment

For the proposed physical hardware deployment, a locally hosted Mosquitto MQTT broker is intended to be used for MQTT communication.

This deployment arrangement is distinct from the EMQX Cloud configuration used during simulation.

## Configuration Resources

This directory may contain:

- MQTT broker configuration references.
- Topic naming conventions.
- MQTT connection settings.
- Supporting communication documentation.

Sensitive information, including broker passwords, authentication tokens and private credentials, must not be published in this public repository.

## Availability Status

The directory structure has been prepared. Separate MQTT configuration files have not yet been added or verified.