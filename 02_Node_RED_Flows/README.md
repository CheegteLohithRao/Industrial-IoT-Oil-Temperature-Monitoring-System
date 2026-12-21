# Node-RED Flow Exports

## Overview

This directory is intended to contain the Node-RED flow exports associated with the Industrial IoT Oil Temperature Monitoring System.

Two separate software implementations are considered.

## Implementation A – Node-RED with ntfy

This implementation uses Node-RED for processing MQTT temperature messages and forwarding notification requests to ntfy.

The corresponding Node-RED flow export will be maintained in:

`Implementation_A/flows.json`

## Implementation B – Node-RED with ThingsBoard CE and Flutter

This implementation uses Node-RED as an intermediary for processing MQTT temperature data and forwarding telemetry to ThingsBoard Community Edition for monitoring through the Flutter application.

The corresponding Node-RED flow export will be maintained in:

`Implementation_B/flows.json`

## File Format

Node-RED flow exports are stored in JSON format.

The exported files can be imported into a Node-RED environment using its flow import functionality.

## Availability Status

The directory structure has been prepared. Actual Node-RED flow exports have not yet been added to this repository.

The listed file paths represent the intended organisation and do not indicate completed or verified flow exports.