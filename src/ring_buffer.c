#include "ring_buffer.h"

void ring_buffer_init(RingBuffer *buffer)
{
    if (buffer == NULL) {
        return;
    }
    buffer->head = 0u;
    buffer->tail = 0u;
    buffer->count = 0u;
}

bool ring_buffer_push(RingBuffer *buffer, const SensorReading *reading)
{
    if (buffer == NULL || reading == NULL || ring_buffer_is_full(buffer)) {
        return false;
    }

    buffer->items[buffer->head] = *reading;
    buffer->head = (buffer->head + 1u) % RING_BUFFER_CAPACITY;
    buffer->count++;
    return true;
}

bool ring_buffer_pop(RingBuffer *buffer, SensorReading *out)
{
    if (buffer == NULL || out == NULL || ring_buffer_is_empty(buffer)) {
        return false;
    }

    *out = buffer->items[buffer->tail];
    buffer->tail = (buffer->tail + 1u) % RING_BUFFER_CAPACITY;
    buffer->count--;
    return true;
}

size_t ring_buffer_size(const RingBuffer *buffer)
{
    return buffer == NULL ? 0u : buffer->count;
}

bool ring_buffer_is_full(const RingBuffer *buffer)
{
    return buffer != NULL && buffer->count == RING_BUFFER_CAPACITY;
}

bool ring_buffer_is_empty(const RingBuffer *buffer)
{
    return buffer == NULL || buffer->count == 0u;
}
