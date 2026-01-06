#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <stddef.h>

/* Status codes */
typedef enum {
    SERIALIZE_OK = 0,
    SERIALIZE_BUFFER_TOO_SMALL,
    SERIALIZE_INVALID_INPUT
} serialize_status_t;

/* Data point */
typedef struct {
    const char *timestamp;
    const char *meter_datetime;
    double total_m3;
    const char *status;
} data_point_t;

/* Device reading */
typedef struct {
    const char *media;
    const char *meter;
    const char *device_id;
    const char *unit;
    data_point_t *data;
    size_t data_count;
} device_reading_t;

/* Values section */
typedef struct {
    size_t device_count;
    device_reading_t *readings;
} values_t;

/* Root gateway object */
typedef struct {
    const char *gateway_id;
    const char *date;
    const char *device_type;
    int interval_minutes;
    int total_readings;
    values_t values;
} gateway_data_t;

/* API function */
serialize_status_t serialize_to_json(
    const gateway_data_t *input,
    char *output,
    size_t output_size
);

#endif
