# Hardware Design Documentation

## Overview

This directory is intended to contain the proposed hardware architecture and interconnection drawings associated with the Industrial IoT Oil Temperature Monitoring System.

The hardware design considers separate transmitter and receiver units connected through a proposed LoRa-based wireless communication arrangement.

## Proposed Transmitter Unit

The proposed transmitter architecture consists of:

- PT100 pipe-clamp temperature sensor.
- MAX31865 RTD interface.
- ESP32-WROOM-32E development board.
- SX1262-based LoRa communication module.
- Associated power supply and antenna connections.

## Proposed Receiver Unit

The proposed receiver architecture consists of:

- ESP32 development board.
- SX1262-based LoRa communication module.
- Associated power supply and antenna connections.
- Interface to the monitoring computer or receiving system.

## Interconnection Drawings

The directory is intended to contain drawings illustrating:

- Transmitter component interconnections.
- Receiver component interconnections.
- Proposed wireless communication arrangement.
- Overall hardware system architecture.

## Implementation Status

The hardware architecture and component interconnections represent the proposed system design.

Physical transmitter and receiver assembly, hardware integration and LoRa communication testing have not been completed.

The drawings and descriptions in this directory must not be interpreted as evidence of a completed physical hardware implementation.