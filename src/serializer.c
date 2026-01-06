#include <stdio.h>
#include <stddef.h>

#include "serializer.h"
#include <stdio.h>

#define APPEND(...)                                      \
    do {                                                 \
        int written = snprintf(ptr, remaining, __VA_ARGS__); \
        if (written < 0 || (size_t)written >= remaining) \
            return SERIALIZE_BUFFER_TOO_SMALL;           \
        ptr += written;                                  \
        remaining -= written;                            \
    } while (0)


serialize_status_t serialize_to_json(
    const gateway_data_t *input,
    char *output,
    size_t output_size
) {
    if (!input || !output || output_size == 0)
        return SERIALIZE_INVALID_INPUT;

    char *ptr = output;
    size_t remaining = output_size;

    APPEND("[{");
    APPEND("\"gatewayId\":\"%s\",", input->gateway_id);
    APPEND("\"date\":\"%s\",", input->date);
    APPEND("\"deviceType\":\"%s\",", input->device_type);
    APPEND("\"interval_minutes\":%d,", input->interval_minutes);
    APPEND("\"total_readings\":%d,", input->total_readings);

    APPEND("\"values\":{");
    APPEND("\"device_count\":%zu,", input->values.device_count);
    APPEND("\"readings\":[");

    for (size_t i = 0; i < input->values.device_count; i++) {
        device_reading_t *r = &input->values.readings[i];

        APPEND("{");
        APPEND("\"media\":\"%s\",", r->media);
        APPEND("\"meter\":\"%s\",", r->meter);
        APPEND("\"deviceId\":\"%s\",", r->device_id);
        APPEND("\"unit\":\"%s\",", r->unit);
        APPEND("\"data\":[");

        for (size_t j = 0; j < r->data_count; j++) {
            data_point_t *d = &r->data[j];

            APPEND("{");
            APPEND("\"timestamp\":\"%s\",", d->timestamp);
            APPEND("\"meter_datetime\":\"%s\",", d->meter_datetime);
            APPEND("\"total_m3\":%.3f,", d->total_m3);
            APPEND("\"status\":\"%s\"", d->status);
            APPEND("}");

            if (j + 1 < r->data_count)
                APPEND(",");
        }

        APPEND("]}");

        if (i + 1 < input->values.device_count)
            APPEND(",");
    }

    APPEND("]}");
    APPEND("}]");

    return SERIALIZE_OK;
}
