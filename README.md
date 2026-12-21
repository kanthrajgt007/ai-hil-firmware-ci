# ai-hil-firmware-ci

![Renode HIL & Pytest CI](https://github.com/kanthrajgt007/ai-hil-firmware-ci/actions/workflows/renode-ci.yml/badge.svg)

Automated Hardware-in-the-Loop (HIL) and CI/CD pipeline for embedded C firmware using zero-hardware ARM Cortex-M4 emulation (**Renode**), static analysis (**cppcheck**), host-side verification (**Pytest**), and an **MCP** server.

## Pipeline Stages (`.github/workflows/renode-ci.yml`)

- **`pytest-and-lint`**
  - Runs static analysis with `cppcheck --enable=warning firmware/main.c`
  - Compiles host test target (`gcc -g -O0 -o firmware/target.elf firmware/main.c`)
  - Executes `pytest test_hil.py -v`
- **`renode-simulation`**
  - Cross-compiles bare-metal ARM Cortex-M4 firmware (`arm-none-eabi-gcc`) using `firmware/stm32_main.c` and `firmware/stm32f4.ld`
  - Uploads the compiled `stm32_target.elf` binary as a GitHub Actions artifact (`stm32-firmware-elf`)
  - Boots the ELF on an emulated STM32F4 platform in Renode (`tests/hil_renode.robot`) and validates live UART output (`BOOT` → `PING`/`PONG` → `READ_SENSOR`)

## Repository Structure

| Path | Description |
| :--- | :--- |
| `.github/workflows/renode-ci.yml` | GitHub Actions workflow running linting, Pytest, ARM cross-compile, and Renode UART simulation |
| `firmware/main.c` | Host-compiled C firmware target for Pytest checks |
| `firmware/stm32_main.c` | Bare-metal STM32F4 firmware implementing UART echo and command handling |
| `firmware/stm32f4.ld` | Linker script matching Renode's `stm32f4.repl` memory map |
| `tests/hil_renode.robot` | Robot Framework test suite verifying STM32F4 boot and UART responses in Renode |
| `test_hil.py` | Pytest HIL verification suite |
| `hil_server.py` | Python MCP server for connecting AI tooling to the HIL workflow |

## Verification Status

Every push and pull request to `main` builds the bare-metal ELF from source and validates it inside Renode before passing CI.
