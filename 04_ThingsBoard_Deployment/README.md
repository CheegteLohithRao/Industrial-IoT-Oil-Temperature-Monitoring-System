# ThingsBoard Community Edition Deployment

## Overview

This directory is intended to contain deployment-related documentation and configuration resources associated with ThingsBoard Community Edition (ThingsBoard CE).

ThingsBoard CE is used in Implementation B as the monitoring platform for receiving and visualising temperature telemetry.

## System Integration

Node-RED acts as an intermediary between the MQTT communication environment and ThingsBoard CE.

The temperature data received through MQTT is processed by Node-RED and forwarded to ThingsBoard CE for monitoring.

The current implementation does not connect the ESP32 directly to ThingsBoard using a device-specific MQTT access token.

## Deployment Environment

ThingsBoard Community Edition is deployed using Docker-based deployment configuration.

The corresponding Docker Compose configuration and supporting deployment resources are intended to be maintained in this directory.

## Directory Contents

| File / Directory | Purpose |
|---|---|
| `docker-compose.yml` | Intended Docker Compose deployment configuration. |
| `configuration/` | Supporting deployment configuration resources, where applicable. |

## Availability Status

The directory structure has been prepared. The actual deployment configuration files have not yet been added or verified in this repository.

No deployment settings or credentials are represented as verified project configurations until the corresponding files are provided and checked.

Sensitive information, including passwords, tokens and private credentials, must not be published.