#include "formatter.h"

#include <stdio.h>

void formatter_print_flags(uint8_t status)
{
    printf("0x%02X [", (unsigned int)status);
    printf("%s", (status & SENSOR_FLAG_TEMP_VALID) ? "TEMP_VALID " : "");
    printf("%s", (status & SENSOR_FLAG_PRESSURE_VALID) ? "PRESSURE_VALID " : "");
    printf("%s", (status & SENSOR_FLAG_TEMP_HIGH) ? "TEMP_HIGH " : "");
    printf("%s", (status & SENSOR_FLAG_PRESSURE_HIGH) ? "PRESSURE_HIGH " : "");
    printf("%s", (status & SENSOR_FLAG_SENSOR_ERROR) ? "SENSOR_ERROR " : "");
    printf("]");
}

void formatter_print_reading(const SensorReading *reading)
{
    if (reading == NULL) {
        fprintf(stderr, "formatter: reading pointer is NULL\n");
        return;
    }

    printf("seq=%04u temp=%.2fC pressure=%.2fkPa status=",
           (unsigned int)reading->sequence,
           (double)reading->temperature_c,
           (double)reading->pressure_kpa);
    formatter_print_flags(reading->status);
    putchar('\n');
}

void formatter_debug_crash(void)
{
    /* Deliberate bug: dereferencing a NULL pointer for the GDB exercise. */
    volatile int *missing_value = NULL;
    *missing_value = 42;
}
