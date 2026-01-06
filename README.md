# Embedded JSON Serializer

## Overview
This project implements an embedded-friendly JSON serialization library
for w-M-Bus related smart meter data.

## Platform
Generic embedded C (tested on desktop, suitable for STM32 / ESP32 / Arduino).

## Language
C (no external libraries).

## Features
- No dynamic memory allocation
- Caller-provided buffer
- Buffer overflow protection
- Strict JSON format compliance

## API
```c
serialize_status_t serialize_to_json(
    const gateway_data_t *input,
    char *output,
    size_t output_size
);
## Example JSON Output

```json
[{
  "gatewayId":"gateway_1234",
  "date":"1970-01-01",
  "deviceType":"stromleser",
  "interval_minutes":15,
  "total_readings":1,
  "values":{
    "device_count":1,
    "readings":[{
      "media":"water",
      "meter":"waterstarm",
      "deviceId":"stromleser_50898527",
      "unit":"m3",
      "data":[{
        "timestamp":"1970-01-01 00:00",
        "meter_datetime":"1970-01-01 00:00",
        "total_m3":107.752,
        "status":"OK"
      }]
    }]
  }
}]

