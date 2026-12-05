CC = gcc
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -g

APP_SOURCES = src/main.c src/sensor.c src/ring_buffer.c src/formatter.c
RING_TEST_SOURCES = tests/test_ring_buffer.c src/ring_buffer.c
SENSOR_TEST_SOURCES = tests/test_sensor.c src/sensor.c

.PHONY: all test clean run

all: sensor_sim

sensor_sim: $(APP_SOURCES) include/sensor.h include/ring_buffer.h include/formatter.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(APP_SOURCES) -o $@

test_ring_buffer: $(RING_TEST_SOURCES) include/sensor.h include/ring_buffer.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(RING_TEST_SOURCES) -o $@

test_sensor: $(SENSOR_TEST_SOURCES) include/sensor.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SENSOR_TEST_SOURCES) -o $@

test: test_ring_buffer test_sensor
	./test_ring_buffer
	./test_sensor

run: sensor_sim
	./sensor_sim

clean:
	rm -f sensor_sim sensor_sim.exe test_ring_buffer test_ring_buffer.exe test_sensor test_sensor.exe core core.*
