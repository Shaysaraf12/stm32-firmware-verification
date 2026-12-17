# STM32 Firmware Verification

[![CI](https://github.com/Shaysaraf12/stm32-firmware-verification/actions/workflows/ci.yml/badge.svg)](https://github.com/Shaysaraf12/stm32-firmware-verification/actions/workflows/ci.yml)

Bare-metal firmware for an STM32F407 (ARM Cortex-M4), written at register level with no vendor HAL, and an automated Python test framework that verifies it pre-silicon in the [Renode](https://renode.io) emulator.

> 🚧 **Work in progress.** Everything below runs today in emulation and in CI. Running the same tests on a physical board is the next stage.

## How it works

```mermaid
flowchart LR
    A["pytest<br/>(Python)"] -- "commands over UART<br/>(TCP socket)" --> B["STM32F407 firmware<br/>(C, bare-metal)"]
    B -- "replies" --> A
    B -- "I2C" --> C["BMP180 sensor"]
    subgraph Renode emulator
        B
        C
    end
```

1. pytest starts Renode in the background, which boots the firmware on an emulated STM32F4 board with a BMP180 sensor on I2C1.
2. The firmware runs a small **test agent**: it reads text commands from USART2 and answers each one with a single line.
3. Each test sends commands, checks the replies, and checks that the firmware is still healthy afterwards.
4. GitHub Actions repeats all of this on every push and publishes an HTML report.

## Firmware

Everything is written from scratch against the reference manual (RM0090): no HAL, no CMSIS, no C library.

| Part | What it does |
|---|---|
| `startup/startup.c`, `linker.ld` | Vector table, reset handler that copies `.data` and zeroes `.bss`, memory layout for 1 MB Flash and 128 KB SRAM |
| `src/uart.c` | USART2 driver: blocking transmit, interrupt-driven receive into a ring buffer |
| `src/systick.c` | 1 ms SysTick timebase, `delay_ms`, timeouts |
| `src/i2c.c` | I2C1 master driver with timeouts, NACK handling and bus recovery |
| `src/cmd.c` | Test agent: line-based command parser |
| `include/regs.h` | Register addresses |

### Test agent commands

| Command | Reply | Notes |
|---|---|---|
| `PING` | `OK PONG` | Liveness check |
| `I2C_ID` | `OK 0x55` | Reads the BMP180 chip ID register (`0xD0`) |
| `I2C_READ AA RR` | `OK 0xVV` | Reads register `RR` from I2C device `AA` (hex) |
| anything else | `ERR UNKNOWN` | |
| bad arguments | `ERR ARGS` | |
| I2C failure | `ERR I2C` | No device, NACK or timeout |

## Tests

| File | What it checks |
|---|---|
| `tests/test_ping.py` | Basic command and reply, unknown commands |
| `tests/test_i2c.py` | Sensor chip ID, reading a device that does not exist, and that the bus still works after that error |
| `tests/test_robustness.py` | A 200-character command (larger than the 64-byte line buffer), 200 commands in a row, garbage input |

`tests/conftest.py` holds the `board` fixture: it starts Renode, connects to the emulated UART over a TCP socket, and shuts everything down after the tests.

## Bugs found along the way

- **I2C bus lock-up after a failed transfer.** A read from an address with no device timed out, and every I2C read after it failed too, including reads from the real sensor. A regression test (`test_sensor_still_works_after_error`) found it. Fixed by issuing a software reset (`SWRST`) and reconfiguring I2C1 after a timeout.
- **The compiler replaced startup loops with `memcpy` and `memset`.** At `-O2`, GCC turned the `.data` copy and `.bss` clear loops into library calls that do not exist in a `-nostdlib` build, and that must not run before RAM is set up anyway. Fixed with `-fno-tree-loop-distribute-patterns`.
- **Emulator clock mismatch.** Renode assumes a 72 MHz SysTick clock, while the real chip runs at 16 MHz after reset, so 1-second delays took 0.22 s. Fixed in the Renode script so timing in emulation matches the hardware.

## Running it

Requirements: `gcc-arm-none-eabi`, `make`, [Renode](https://github.com/renode/renode/releases) 1.17, Python 3.12.

```bash
# Build the firmware
make -C firmware

# Run all tests (Renode starts and stops automatically)
python3 -m venv .venv && source .venv/bin/activate
pip install -r requirements.txt
pytest tests/ -v --html=reports/report.html --self-contained-html
```

To try the firmware by hand, run `renode renode/board.resc`, type `start`, and type commands into the `usart2` window.

## Project layout

```
firmware/       C firmware: startup, linker script, drivers, Makefile
renode/         Renode script: board, BMP180 sensor, UART socket
tests/          pytest framework and tests
.github/        CI workflow
```

## Next steps

- Run the same firmware and tests on a physical STM32F4 board (hardware-in-the-loop)
- Read and convert BMP180 temperature and pressure values
- SPI driver
