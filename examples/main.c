#include <stdio.h>
#include "serializer.h"

int main(void) {
    data_point_t data = {
        .timestamp = "1970-01-01 00:00",
        .meter_datetime = "1970-01-01 00:00",
        .total_m3 = 107.752,
        .status = "OK"
    };

    device_reading_t device = {
        .media = "water",
        .meter = "waterstarm",
        .device_id = "stromleser_50898527",
        .unit = "m3",
        .data = &data,
        .data_count = 1
    };

    values_t values = {
        .device_count = 1,
        .readings = &device
    };

    gateway_data_t gateway = {
        .gateway_id = "gateway_1234",
        .date = "1970-01-01",
        .device_type = "stromleser",
        .interval_minutes = 15,
        .total_readings = 1,
        .values = values
    };

    char json[1024];

    serialize_status_t status = serialize_to_json(&gateway, json, sizeof(json));

    if (status == SERIALIZE_OK) {
        printf("%s\n", json);
    } else {
        printf("Serialization failed\n");
    }

    return 0;
}
