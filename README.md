# Sensor Data Simulator in C

A small C11 command-line project that simulates temperature and pressure readings, stores recent samples in a fixed-size ring buffer, and prints structured output.

## Requirements

- GCC or another C11 compiler
- GNU Make
- GDB for the debugging exercise

## Build and run

```sh
make
./sensor_sim          # generate 15 readings by default
./sensor_sim 5        # generate 5 readings
make test             # run ring-buffer unit tests
```

The ring buffer has 10 slots. If more than 10 samples are generated, the application removes the oldest sample before inserting the new one. The final output therefore contains the newest 10 readings, in chronological order.

## Project layout

```text
include/                 Public module interfaces
  sensor.h               Reading structure and status-bit API
  ring_buffer.h          Fixed-capacity circular buffer API
  formatter.h            Structured terminal output API
src/
  main.c                 CLI and simulation loop
  sensor.c               Simulated sensor and bit operations
  ring_buffer.c          Circular-buffer implementation
  formatter.c            Output formatting
 tests/
  test_ring_buffer.c     Ring-buffer unit tests
Makefile
README.md
```

## Status byte and bit operations

`SensorReading.status` is a `uint8_t`, so all status flags fit in one byte:

| Bit | Mask | Meaning |
|---:|---:|---|
| 0 | `0x01` | Temperature reading valid |
| 1 | `0x02` | Pressure reading valid |
| 2 | `0x04` | Temperature is high |
| 3 | `0x08` | Pressure is high |
| 4 | `0x10` | Sensor error |

Setting a flag uses OR (`status | mask`). Clearing a flag uses AND with the inverted mask (`status & ~mask`). Both operations preserve all unrelated bits. For example, `sensor_set_flag(&reading, SENSOR_FLAG_TEMP_HIGH, true)` changes only bit 2.

## Unit tests

`make test` checks empty-buffer behavior, FIFO order, rejection when full, and wraparound after the read/write indices reach the end of the array.

## GDB exercise: locate the deliberate crash

The program includes an intentionally faulty path, isolated behind `--crash-demo`. It dereferences a null pointer in `formatter_debug_crash()`. This is a debugging exercise, not part of normal simulation.

Build with debug symbols (already enabled by `-g`) and run:

```sh
gdb ./sensor_sim
(gdb) run --crash-demo
(gdb) backtrace
(gdb) frame 0
(gdb) list
(gdb) print missing_value
```

GDB should stop at the invalid write in `formatter_debug_crash`, and `backtrace` should show the call chain through `main`. The local pointer `missing_value` is null. The root cause is using a pointer that does not refer to a valid object. A real fix is to remove this debug-only path or validate the pointer before dereferencing it. Do not invoke `--crash-demo` in normal use.

## Exit-test practice

1. **Explain pointers in two minutes:** a pointer stores an address; `&object` obtains an object's address; `*pointer` accesses the object at that address. Explain why functions can use pointers to modify caller-owned data, and why null or dangling pointers must not be dereferenced.
2. **Flip one bit:** to set bit `n`, use `value |= (uint8_t)(1u << n)`. To clear it, use `value &= (uint8_t)~(1u << n)`. To toggle it, use `value ^= (uint8_t)(1u << n)`. These preserve every other bit.
3. **Debug the crash:** run the isolated crash path under GDB and use `backtrace`, `frame`, `list`, and `print` to identify the invalid pointer and source line.
