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
make test             # run all unit tests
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
  test_sensor.c          Sensor status-flag unit tests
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

Run `make test` to execute both test suites:

- `test_ring_buffer.c`: checks empty-buffer behavior, FIFO order, rejection when full, and wraparound.
- `test_sensor.c`: checks setting and clearing status flags and null-pointer handling.

## GDB exercise: locate the deliberate crash

The program includes an intentionally faulty path, isolated behind `--crash-demo`. It dereferences a null pointer in `formatter_debug_crash()`. This is a debugging exercise, not part of normal simulation.

Build with debug symbols (already enabled by `-g`) and run:

```sh
gdb ./sensor_sim
(gdb) set pagination off
(gdb) break formatter_debug_crash
(gdb) run --crash-demo
(gdb) next
(gdb) print missing_value
(gdb) backtrace
(gdb) list
```

GDB should stop at the invalid write in `formatter_debug_crash`, and `backtrace` should show the call chain through `main`. The local pointer `missing_value` is null. The root cause is using a pointer that does not refer to a valid object. A real fix is to remove this debug-only path or validate the pointer before dereferencing it. Do not invoke `--crash-demo` in normal use.

## Technical Concepts Demonstrated

- C11 programming and modular source organization
- Fixed-capacity ring buffers and FIFO data handling
- Bitwise operations for packed sensor status flags
- Basic null-pointer validation
- Unit testing with assertions
- Debugging segmentation faults using GDB
- Build automation with GNU Make
