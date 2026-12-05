#include "sensor.h"

#include <assert.h>
#include <stdio.h>

static void test_set_flag(void)
{
    SensorReading reading = {0};

    sensor_set_flag(&reading, SENSOR_FLAG_TEMP_HIGH, true);

    assert(sensor_has_flag(&reading, SENSOR_FLAG_TEMP_HIGH));
    assert(reading.status == 0x04u);
}

static void test_clear_flag_preserves_other_bits(void)
{
    SensorReading reading = {0};

    sensor_set_flag(&reading, SENSOR_FLAG_TEMP_HIGH, true);
    sensor_set_flag(&reading, SENSOR_FLAG_SENSOR_ERROR, true);

    sensor_set_flag(&reading, SENSOR_FLAG_TEMP_HIGH, false);

    assert(!sensor_has_flag(&reading, SENSOR_FLAG_TEMP_HIGH));
    assert(sensor_has_flag(&reading, SENSOR_FLAG_SENSOR_ERROR));
    assert(reading.status == 0x10u);
}

static void test_null_pointer_handling(void)
{
    assert(!sensor_read(1u, NULL));
    assert(!sensor_has_flag(NULL, SENSOR_FLAG_TEMP_HIGH));

    sensor_set_flag(NULL, SENSOR_FLAG_TEMP_HIGH, true);
}

int main(void)
{
    test_set_flag();
    test_clear_flag_preserves_other_bits();
    test_null_pointer_handling();

    puts("All sensor tests passed.");
    return 0;
}
