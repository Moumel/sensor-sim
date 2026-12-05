#include "formatter.h"
#include "ring_buffer.h"
#include "sensor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *program)
{
    fprintf(stderr, "Usage: %s [number-of-readings | --crash-demo]\n", program);
}

int main(int argc, char **argv)
{
    unsigned long requested = 15ul;
    RingBuffer buffer;

    if (argc > 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    if (argc == 2 && strcmp(argv[1], "--crash-demo") == 0) {
        formatter_debug_crash();
        return EXIT_FAILURE;
    }
    if (argc == 2) {
        char *end = NULL;
        requested = strtoul(argv[1], &end, 10);
        if (end == argv[1] || *end != '\0' || requested == 0ul || requested > 100000ul) {
            print_usage(argv[0]);
            return EXIT_FAILURE;
        }
    }

    ring_buffer_init(&buffer);
    puts("# Sensor simulator: newest readings retained in a 10-slot ring buffer");

    for (unsigned long i = 0ul; i < requested; ++i) {
        SensorReading reading;
        if (!sensor_read((uint32_t)(i + 1ul), &reading)) {
            fputs("sensor read failed\n", stderr);
            return EXIT_FAILURE;
        }

        /* When full, discard the oldest item to retain the newest sample. */
        if (ring_buffer_is_full(&buffer)) {
            SensorReading discarded;
            (void)ring_buffer_pop(&buffer, &discarded);
        }
        if (!ring_buffer_push(&buffer, &reading)) {
            fputs("ring buffer push failed\n", stderr);
            return EXIT_FAILURE;
        }
    }

    SensorReading current;
    while (ring_buffer_pop(&buffer, &current)) {
        formatter_print_reading(&current);
    }
    return EXIT_SUCCESS;
}
