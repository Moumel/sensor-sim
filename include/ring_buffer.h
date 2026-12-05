#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include "sensor.h"

#define RING_BUFFER_CAPACITY 10u

typedef struct {
    SensorReading items[RING_BUFFER_CAPACITY];
    size_t head;  /* next position to write */
    size_t tail;  /* next position to read */
    size_t count;
} RingBuffer;

void ring_buffer_init(RingBuffer *buffer);
bool ring_buffer_push(RingBuffer *buffer, const SensorReading *reading);
bool ring_buffer_pop(RingBuffer *buffer, SensorReading *out);
size_t ring_buffer_size(const RingBuffer *buffer);
bool ring_buffer_is_full(const RingBuffer *buffer);
bool ring_buffer_is_empty(const RingBuffer *buffer);

#endif
