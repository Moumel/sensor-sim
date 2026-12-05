#include "sensor.h"

#include <stdlib.h>

bool sensor_read(uint32_t sequence, SensorReading *out)
{
    if (out == NULL) {
        return false;
    }

    /* Deterministic pseudo-sensor values keep runs reproducible. */
    out->sequence = sequence;
    out->temperature_c = 18.0f + (float)(rand() % 1700) / 100.0f;
    out->pressure_kpa = 98.0f + (float)(rand() % 500) / 100.0f;
    out->status = 0u;

    sensor_set_flag(out, SENSOR_FLAG_TEMP_VALID, true);
    sensor_set_flag(out, SENSOR_FLAG_PRESSURE_VALID, true);
    sensor_set_flag(out, SENSOR_FLAG_TEMP_HIGH, out->temperature_c >= 30.0f);
    sensor_set_flag(out, SENSOR_FLAG_PRESSURE_HIGH, out->pressure_kpa >= 102.0f);
    return true;
}

void sensor_set_flag(SensorReading *reading, SensorFlag flag, bool enabled)
{
    if (reading == NULL) {
        return;
    }

    if (enabled) {
        reading->status = (uint8_t)(reading->status | (uint8_t)flag);
    } else {
        reading->status = (uint8_t)(reading->status & (uint8_t)~(uint8_t)flag);
    }
}

bool sensor_has_flag(const SensorReading *reading, SensorFlag flag)
{
    return reading != NULL && (reading->status & (uint8_t)flag) != 0u;
}
