# STNav: Bare-Metal STM32 I2C Driver for LSM303

## Overview

STNav is a custom, bare-metal I2C Board Support Package (BSP) and device driver built for the LSM303 6-axis eCompass (Accelerometer/Magnetometer) using the STM32 microcontroller.

Unlike standard hobbyist projects that rely on Arduino abstractions or the heavy STM32 HAL (Hardware Abstraction Layer), this project is built entirely from the ground up using the **STM32 Low-Layer (LL) API**. The goal is to interface directly with the v2 I2C silicon state machine, manage internal peripheral registers, and handle hardware flags (`TXIS`, `RXNE`, `TC`) precisely at the clock-cycle level.

## Motivation

This project serves as a practical exploration of embedded systems architecture, specifically targeting the skills required for semiconductor R\&D and ASIC/FPGA design:

  * **Bypassing Abstractions:** Moving away from HAL to understand exactly what happens on the physical wires and inside the memory-mapped registers.
  * **Hardware-Level Debugging:** Building non-blocking debug telemetry and interpreting logic states without disturbing the timing of the physical I2C bus.
  * **Silicon State Machines:** Mastering the exact sequence of START, Address Shifting, RESTART, and STOP conditions required by the I2C protocol.

## Architecture & Tech Stack

  * **Microcontroller:** STM32 (e.g., STM32F3 / STM32H7 series)
  * **Peripheral API:** STM32 Low-Layer (LL) API
  * **Sensor:** LSM303DLHC (3D Accelerometer and 3D Magnetometer)
  * **Protocol:** I2C (Inter-Integrated Circuit) - 100kHz Standard Mode / 400kHz Fast Mode

### File Structure

The codebase strictly adheres to standard enterprise C architecture, separating the public interfaces from private hardware implementations:

  * `bsp.h` / `bsp.c` : The Board Support Package. Contains the pure I2C read/write wrappers (e.g., `BSP_I2C_WriteReg`, `BSP_I2C_ReadReg`) that handle the `LL_I2C_HandleTransfer` mega-macros and flag polling.
  * `lsm303.h` / `lsm303.c` : The application-layer sensor driver. (Currently in development to handle power modes, data rates, and axis parsing).
  * `main.c` : Application entry point and non-blocking heartbeat execution.

## Key Development Milestones & Technical Challenges

This repository also serves as an engineering log. During the development of the I2C BSP, several deep-hardware challenges were encountered and solved:

1.  **The `NBYTES` State Machine Trap**
      * *Challenge:* Managing the internal `CR2` payload countdown timer. Setting `NBYTES = 2` during a Write phase is correct, but sending a RESTART for a Read phase requires strictly segregating the transaction into two distinct 1-byte phases to prevent the silicon from locking up.
2.  **The "Heisenbug" (Debugger Observer Effect)**
      * *Challenge:* The `RXNE` (Receive Data Register Not Empty) loop infinitely hanging when stepping through code.
      * *Solution:* Discovered that the IDE debugger physically reads the memory register to update the screen, which automatically clears the hardware `RXNE` flag before the CPU can read it. Solved by implementing NACK escape hatches and analyzing runtime execution without breakpoints.
3.  **Ghost Registers & Datasheet Discrepancies**
      * *Challenge:* The official LSM303DLHC RM0316 datasheet lists accelerometer registers `0x00` through `0x1F` as "Reserved".
      * *Solution:* By treating the silicon as the ultimate source of truth, successfully proved that the legacy `WHO_AM_I` register at `0x0F` still exists and returns the hardcoded device signature `0x33`, providing a crucial initialization sanity check.

## Getting Started

### Hardware Setup

1.  Connect the LSM303 SDA and SCL pins to the corresponding I2C pins on your STM32 Nucleo/Discovery board.
2.  Ensure pull-up resistors (typically 4.7kΩ) are present on the I2C lines if not provided by the sensor breakout board.
3.  Connect the sensor's VIN/VDD to the STM32 3.3V output.

### Software Setup

1.  Clone this repository:
    ```bash
    git clone https://github.com/darkshot25/STNav.git
    ```
2.  Open the project folder in **STM32CubeIDE**.
3.  Build the project (`Ctrl + B`).
4.  Flash the firmware to the board using the ST-LINK debugger.
5.  Open a Serial Terminal (e.g., TeraTerm, PuTTY) connected to the ST-LINK Virtual COM port at `115200` baud to view the `WHO_AM_I` telemetry.

## Future Roadmap

  * [x] I2C Polling BSP implementation
  * [x] Non-blocking Debug Infrastructure (UART + Heartbeat)
  * [x] `WHO_AM_I` Sanity Check verification
  * [ ] Multi-byte contiguous axis reading using `AUTOEND` and `TransferSize` scaling
  * [ ] High-frequency vibration data acquisition pipeline
  * [ ] Migration to DMA/Interrupt-driven I2C for zero-CPU-overhead data streaming
