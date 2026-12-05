#include "ring_buffer.h"

#include <assert.h>
#include <stdio.h>

static SensorReading make_reading(unsigned int sequence)
{
    SensorReading reading = {0};
    reading.sequence = sequence;
    reading.temperature_c = 20.0f;
    reading.pressure_kpa = 100.0f;
    return reading;
}

static void test_empty_buffer(void)
{
    RingBuffer buffer;
    SensorReading out;
    ring_buffer_init(&buffer);
    assert(ring_buffer_is_empty(&buffer));
    assert(ring_buffer_size(&buffer) == 0u);
    assert(!ring_buffer_pop(&buffer, &out));
}

static void test_push_and_pop_fifo(void)
{
    RingBuffer buffer;
    SensorReading out;
    ring_buffer_init(&buffer);

    for (unsigned int i = 1u; i <= 3u; ++i) {
        SensorReading reading = make_reading(i);
        assert(ring_buffer_push(&buffer, &reading));
    }
    assert(ring_buffer_size(&buffer) == 3u);

    for (unsigned int i = 1u; i <= 3u; ++i) {
        assert(ring_buffer_pop(&buffer, &out));
        assert(out.sequence == i);
    }
    assert(ring_buffer_is_empty(&buffer));
}

static void test_full_buffer_rejects_push(void)
{
    RingBuffer buffer;
    ring_buffer_init(&buffer);
    for (unsigned int i = 0u; i < RING_BUFFER_CAPACITY; ++i) {
        SensorReading reading = make_reading(i);
        assert(ring_buffer_push(&buffer, &reading));
    }
    assert(ring_buffer_is_full(&buffer));
    SensorReading extra = make_reading(999u);
    assert(!ring_buffer_push(&buffer, &extra));
    assert(ring_buffer_size(&buffer) == RING_BUFFER_CAPACITY);
}

static void test_wraparound(void)
{
    RingBuffer buffer;
    SensorReading out;
    ring_buffer_init(&buffer);

    for (unsigned int i = 0u; i < RING_BUFFER_CAPACITY; ++i) {
        SensorReading reading = make_reading(i);
        assert(ring_buffer_push(&buffer, &reading));
    }
    for (unsigned int i = 0u; i < 4u; ++i) {
        assert(ring_buffer_pop(&buffer, &out));
        assert(out.sequence == i);
    }
    for (unsigned int i = 10u; i < 14u; ++i) {
        SensorReading reading = make_reading(i);
        assert(ring_buffer_push(&buffer, &reading));
    }
    for (unsigned int expected = 4u; expected < 14u; ++expected) {
        assert(ring_buffer_pop(&buffer, &out));
        assert(out.sequence == expected);
    }
    assert(ring_buffer_is_empty(&buffer));
}

int main(void)
{
    test_empty_buffer();
    test_push_and_pop_fifo();
    test_full_buffer_rejects_push();
    test_wraparound();
    puts("All ring-buffer tests passed.");
    return 0;
}
