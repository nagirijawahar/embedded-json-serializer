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
