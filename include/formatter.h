#ifndef FORMATTER_H
#define FORMATTER_H

#include "sensor.h"

void formatter_print_reading(const SensorReading *reading);
void formatter_print_flags(uint8_t status);

/* Intentionally faulty demonstration used only with --crash-demo and GDB. */
void formatter_debug_crash(void);

#endif
