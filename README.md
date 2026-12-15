# Poultry Farm Automation System

**Dual-microcontroller heater control and distributed environmental monitoring**

![ESP32](https://img.shields.io/badge/ESP32-MicroPython-087E8B)
![STM32](https://img.shields.io/badge/STM32L051-Embedded_C-24557A)
![PCB](https://img.shields.io/badge/PCB-Altium_Designer-9A6A22)
![Status](https://img.shields.io/badge/Status-Controller_Prototype-596574)

[Design principles](#design-principles) · [Architecture](#system-architecture) · [Hardware](#hardware-design) · [Firmware](#firmware) · [Validation](#prototype-and-validation)

## Overview

This project addresses a practical problem in poultry-house heating: maintaining a local control path when the network-facing processor becomes unresponsive.

The controller combines an ESP32 for network communication and application logic with an STM32L051 for physical I/O and local heater supervision. The two processors communicate through SPI and a separate GPIO heartbeat. A thermostat provides an alternative source of heater commands when the heartbeat expires.

The wider design incorporates a central monitoring server and four Bluetooth sensors connected through a Bluetooth-to-Wi-Fi proxy.

## Design principles

| Principle | Application |
| --- | --- |
| Separation of concerns | Networking, application logic and the display are assigned to the ESP32; physical control and supervision are assigned to the STM32. |
| Fault containment | The local thermostat control path does not require the ESP32 to execute heater commands. |
| Graceful degradation | Loss of the processor heartbeat transfers heater command authority to the local thermostat. |
| Independent supervision | A dedicated GPIO heartbeat is monitored separately from SPI data transactions. |
| Observability | Requested outputs, physical heater feedback and local indicators expose different aspects of system operation. |
| Modularity | Defined interfaces separate controller firmware, server monitoring and distributed sensing. |
| Hardware–software co-design | The custom PCB and both firmware implementations are developed around the same control architecture. |

## System architecture

```mermaid
flowchart TB
    subgraph Monitoring["Monitoring layer — planned"]
        S["Four Bluetooth sensors"] -->|Bluetooth| P["Bluetooth-to-Wi-Fi proxy"]
        P -->|Wi-Fi| C["Central monitoring server"]
    end
    subgraph Controller["Dual-microcontroller controller"]
        E["ESP32<br/>Network and application layer"]
        M["STM32L051<br/>Local control and supervision"]
        D["OLED display"]
        E <-->|SPI| M
        E -->|GPIO heartbeat| M
        E -->|I2C| D
    end
    C <-.->|Planned network integration| E
    T["Local thermostat"] --> M
    M -->|Heater command| H["Heater control board"]
    H -->|Activity and fault feedback| M
    classDef network fill:#E3F2F5,stroke:#087E8B,color:#12333F
    classDef local fill:#E4ECF5,stroke:#24557A,color:#17324D
    class E,D network
    class M,T,H local
```

### Control authority

| Condition | Controller response |
| --- | --- |
| ESP32 heartbeat present | Accept remote SPI write commands. |
| No heartbeat transition for more than 60 seconds | Reject remote writes and follow the local thermostat. |
| Heartbeat resumes | Enable remote writes again. |

The heartbeat supervises processor activity, not network reachability. Local fallback is a continuity mechanism, not a replacement for independent heater safety protections.

## Hardware design

The custom motherboard integrates the ESP32 development module and STM32L051C8T6 microcontroller. The Altium Designer project includes schematics, PCB routing, a custom ESP32 library, design rules and bill of materials.

### PCB revision v0.2

| Top side | Underside |
| :---: | :---: |
| ![Top PCB layout](docs/pcb-v02-top.png) | ![Bottom PCB layout](docs/pcb-v02-bottom.png) |
| ESP32 module headers | STM32 footprint and routing |

Both v0.1 and v0.2 were fabricated.

[Motherboard design](hardware/Motherboard/) · [Altium project](hardware/Motherboard/PCB_Project.PrjPcb) · [Schematic](hardware/Motherboard/Sheet2.SchDoc) · [PCB layout](hardware/Motherboard/PCB1.PcbDoc)

## Firmware

### ESP32 — MicroPython

The ESP32 hosts an HTTP/JSON interface over Wi-Fi, manages the local display and exchanges commands and status information with the STM32. Timer flags coordinate periodic application tasks.

| Method | Endpoint | Function |
| --- | --- | --- |
| POST | `/login` | Check supplied credentials. |
| GET | `/status` | Return cached input readings and requested outputs. |
| POST | `/relay` | Update requested output values. |

Additional interfaces include the SPI master, dedicated heartbeat output and 128 × 64 SSD1306 OLED display over I²C. Requested heater output and physical heater feedback are represented separately.

[ESP32 source](firmware/esp32/) · [Main application](firmware/esp32/main.py) · [Configuration template](firmware/esp32/config.example.py)

### STM32 — Embedded C

The STM32 firmware uses STM32 HAL and provides interrupt-driven SPI reception, main-loop command processing, local thermostat fallback, status indicators and UART diagnostics.

Five logical input channels and six logical output channels are defined in the firmware. Heater command authority is selected according to the state of the ESP32 heartbeat.

[STM32 project](firmware/stm32/) · [Application logic](firmware/stm32/Core/Src/app.c) · [Application definitions](firmware/stm32/Core/Inc/app.h)

### Communication interfaces

| Interface | Role |
| --- | --- |
| SPI | Three-byte application frames containing operation, channel and value. |
| GPIO | Processor heartbeat and physical control signals. |
| I²C | Local OLED display. |
| UART | STM32 diagnostic output. |
| Wi-Fi / HTTP | Network-based command and status interface. |

## Central monitoring and Bluetooth sensing

The planned monitoring layer aggregates environmental measurements from four Bluetooth sensors through a Bluetooth-to-Wi-Fi proxy. The central server is intended to collect sensor readings and controller status without replacing the local heater control path. End-to-end integration has not yet been demonstrated.

## Prototype and validation

Two PCB revisions were fabricated and the ESP32 and STM32 firmware were developed. Preliminary bench testing confirmed interprocessor communication and included interruption of the ESP32 heartbeat to check thermostat takeover.

Takeover and recovery times have not been characterised experimentally, and field reliability remains unquantified. The controller is an engineering prototype requiring electrical and operational validation before deployment. The HTTP interface uses unencrypted credentials and is intended for an isolated test network.

## Repository structure

| Directory | Contents |
| --- | --- |
| [hardware/](hardware/) | PCB projects, component libraries and fabricated revisions. |
| [firmware/esp32/](firmware/esp32/) | MicroPython application and communication interface. |
| [firmware/stm32/](firmware/stm32/) | Embedded C controller firmware. |
| [docs/](docs/) | Architecture documentation and PCB illustrations. |
| [deployment/](deployment/) | ESP32 MicroPython deployment package. |
| [datasheets/](datasheets/) | Component reference material. |

[Technical project overview (PDF)](docs/Project-overview-controller-monitoring-1.pdf)
