#ifndef SENSOR_H
#define SENSOR_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    SENSOR_FLAG_TEMP_VALID     = 1u << 0,
    SENSOR_FLAG_PRESSURE_VALID = 1u << 1,
    SENSOR_FLAG_TEMP_HIGH      = 1u << 2,
    SENSOR_FLAG_PRESSURE_HIGH  = 1u << 3,
    SENSOR_FLAG_SENSOR_ERROR   = 1u << 4
} SensorFlag;

typedef struct {
    uint32_t sequence;
    float temperature_c;
    float pressure_kpa;
    uint8_t status;
} SensorReading;

/* Generate one simulated reading. The caller owns the output object. */
bool sensor_read(uint32_t sequence, SensorReading *out);

/* Set or clear one flag without changing any other status bits. */
void sensor_set_flag(SensorReading *reading, SensorFlag flag, bool enabled);
bool sensor_has_flag(const SensorReading *reading, SensorFlag flag);

#endif
