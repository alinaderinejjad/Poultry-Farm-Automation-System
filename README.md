# Poultry Farm Automation System

**Dual-microcontroller heater control and distributed environmental monitoring**

![ESP32](https://img.shields.io/badge/ESP32-MicroPython-087E8B)
![STM32](https://img.shields.io/badge/STM32L051-Embedded_C-24557A)
![PCB](https://img.shields.io/badge/PCB-Altium_Designer-9A6A22)
![Monitoring](https://img.shields.io/badge/Monitoring-Home_Assistant-087E8B)
![Grafana](https://img.shields.io/badge/Visualisation-Grafana-EF7900)

[Design principles](#design-principles) · [Architecture](#system-architecture) · [Hardware](#hardware-design) · [Firmware](#firmware) · [Monitoring](#environmental-monitoring) · [Validation](#prototype-and-validation)

## Overview

I started this project to address a practical problem in poultry-house heating and environmental monitoring. I wanted to monitor temperature and humidity remotely while retaining a local path for heater control if the network-facing processor stopped responding.

The project has two parts: a distributed monitoring system that I deployed at the farm, and a custom heater controller that I designed, fabricated and bench-tested. I used Home Assistant and Grafana for monitoring, and developed a dual-microcontroller PCB for heater control. Integration of the custom controller with the monitoring server remains separate from the deployed environmental monitoring system.

## Design principles

| Principle | Application |
| --- | --- |
| Separation of concerns | I assigned networking, application logic and display functions to the ESP32, and physical I/O and supervision to the STM32. |
| Fault containment | The local thermostat control path does not require the ESP32 to execute heater commands. |
| Graceful degradation | When the processor heartbeat expires, the STM32 switches heater command authority to the thermostat. |
| Independent supervision | A dedicated GPIO heartbeat is monitored separately from SPI transactions. |
| Observability | Requested outputs, physical heater feedback and environmental measurements represent different aspects of system operation. |
| Interoperability | I configured commercial Bluetooth sensors with alternative firmware and integrated them through an ESPHome proxy into the IP network. |
| Modularity | The sensing, networking, data collection, visualisation and local control functions are separated so that individual components can be changed independently within their interfaces. |
| Virtualisation | I ran Home Assistant and the Ubuntu server hosting Grafana in separate virtual machines on the same ESXi host. |
| Hardware–software co-design | I developed the custom PCB and both controller firmware implementations around the same control architecture. |

## System architecture

### Environmental monitoring — deployed

```mermaid
flowchart TB
    subgraph Farm["Poultry house"]
        S["Mijia temperature and humidity sensors<br/>PVVX firmware"] -->|BLE| P["ESP32<br/>ESPHome Bluetooth proxy"]
        P -->|Wi-Fi| AP["Wireless access point"]
    end
    AP --> LAN["Farm IP network"]
    subgraph Host["VMware ESXi host"]
        HA["Home Assistant VM"]
        DS["Monitoring data source<br/>Exact backend not documented"]
        G["Ubuntu VM<br/>Grafana"]
        HA --> DS --> G
    end
    LAN --> HA
    G --- WAN["Internet access<br/>Static public IP"]
    WAN --- U["Remote dashboard viewer"]
    classDef edge fill:#E3F2F5,stroke:#087E8B,color:#12333F
    classDef server fill:#E4ECF5,stroke:#24557A,color:#17324D
    class S,P,AP edge
    class HA,DS,G server
```

The diagram represents the logical data path. The original data-source configuration between Home Assistant and Grafana is not included; its placement in the diagram does not imply a separate server or virtual machine.

### Heater controller — prototype

```mermaid
flowchart LR
    E["ESP32<br/>Network and application layer"] <-->|SPI| M["STM32L051<br/>Local control and supervision"]
    E -->|GPIO heartbeat| M
    E -->|I2C| D["OLED display"]
    T["Local thermostat"] --> M
    M -->|Heater command| H["Heater control board"]
    H -->|Activity and fault feedback| M
    classDef network fill:#E3F2F5,stroke:#087E8B,color:#12333F
    classDef local fill:#E4ECF5,stroke:#24557A,color:#17324D
    class E,D network
    class M,T,H local
```

The controller exposes a network interface for commands and status, but the combined closed-loop operation with Home Assistant has not been demonstrated.

### Control authority

| Condition | Controller response |
| --- | --- |
| ESP32 heartbeat present | Accept remote SPI write commands. |
| No heartbeat transition for more than 60 seconds | Reject remote writes and follow the local thermostat. |
| Heartbeat resumes | Enable remote writes again. |

The heartbeat supervises processor activity, not network reachability. Local fallback is a continuity mechanism, not a replacement for independent heater safety protections.

## Hardware design

I designed a custom motherboard integrating an ESP32 development module and an STM32L051C8T6 microcontroller. The Altium Designer project includes schematics, PCB routing, a custom ESP32 library, design rules and a bill of materials.

### PCB revision v0.2

| Top side | Underside |
| :---: | :---: |
| ![Top PCB layout](docs/pcb-v02-top.png) | ![Bottom PCB layout](docs/pcb-v02-bottom.png) |
| ESP32 module headers | STM32 footprint and routing |

Both v0.1 and v0.2 were fabricated.

[Motherboard design](hardware/Motherboard/) · [Altium project](hardware/Motherboard/PCB_Project.PrjPcb) · [Schematic](hardware/Motherboard/Sheet2.SchDoc) · [PCB layout](hardware/Motherboard/PCB1.PcbDoc)

## Firmware

### ESP32 — MicroPython

I developed an HTTP/JSON interface over Wi-Fi for exchanging commands and status information with the controller. The ESP32 also manages the local display and sends the STM32 a separate GPIO heartbeat. Timer flags coordinate periodic application tasks.

| Method | Endpoint | Function |
| --- | --- | --- |
| POST | `/login` | Check supplied credentials. |
| GET | `/status` | Return cached input readings and requested outputs. |
| POST | `/relay` | Update requested output values. |

Additional interfaces include the SPI master and the 128 × 64 SSD1306 OLED display over I²C. Requested heater output and physical heater feedback are represented separately.

[ESP32 source](firmware/esp32/) · [Main application](firmware/esp32/main.py) · [Configuration template](firmware/esp32/config.example.py)

### STM32 — Embedded C

I implemented the STM32 firmware using STM32 HAL, with interrupt-driven SPI reception, main-loop command processing, local thermostat fallback, status indicators and UART diagnostics.

Five logical input channels and six logical output channels are defined in the firmware. Heater command authority is selected according to the state of the ESP32 heartbeat.

[STM32 project](firmware/stm32/) · [Application logic](firmware/stm32/Core/Src/app.c) · [Application definitions](firmware/stm32/Core/Inc/app.h)

### Communication interfaces

| Interface | Role |
| --- | --- |
| SPI | Three-byte application frames containing operation, channel and value. |
| GPIO | Processor heartbeat and physical control signals. |
| I²C | Local OLED display. |
| UART | STM32 diagnostic output. |
| Bluetooth LE | Wireless environmental measurements. |
| Wi-Fi / IP | Proxy connection to the monitoring server and the controller network interface. |
| HTTP / JSON | Controller command and status interface. |

## Environmental monitoring

I used Xiaomi Mijia temperature and humidity sensors in the poultry house and flashed them with alternative firmware using the PVVX browser-based TelinkMiFlasher. I configured the sensors to transmit measurements in a format compatible with the monitoring stack.

I deployed a separate ESP32 board running ESPHome as a Bluetooth proxy. The board connected to a wireless access point installed inside the poultry house and forwarded Bluetooth traffic to Home Assistant over the local IP network.

On the server, I ran Home Assistant as a virtual machine on VMware ESXi. I installed Grafana on a separate Ubuntu virtual machine on the same host and used it to visualise the collected environmental data. A static public IP subscription allowed me to access the monitoring dashboard over the Internet.

[Monitoring architecture](monitoring/README.md) · [Sensor firmware](monitoring/sensors/firmware-configuration.md) · [ESPHome example](monitoring/esphome/README.md) · [Home Assistant](monitoring/home-assistant/README.md) · [Grafana](monitoring/grafana/README.md)

## Prototype and validation

I fabricated two PCB revisions and developed the ESP32 and STM32 firmware. During preliminary bench testing, I confirmed interprocessor communication and interrupted the ESP32 heartbeat to check thermostat takeover.

Takeover and recovery times have not been characterised experimentally, and field reliability of the custom heater controller remains unquantified. It requires electrical and operational validation before deployment. Its HTTP interface uses unencrypted credentials and is intended for an isolated test network.

The environmental monitoring subsystem was deployed separately and used for remote viewing. The original ESPHome configuration, Grafana dashboard export and data-source settings are not included. No measured system availability or sensor accuracy figures are claimed.

## Repository structure

| Directory | Contents |
| --- | --- |
| [hardware/](hardware/) | PCB projects, component libraries and fabricated revisions. |
| [firmware/esp32/](firmware/esp32/) | MicroPython controller application. |
| [firmware/stm32/](firmware/stm32/) | Embedded C controller firmware. |
| [monitoring/](monitoring/) | Environmental monitoring architecture, component documentation and an illustrative proxy configuration. |
| [docs/](docs/) | Architecture documentation and PCB illustrations. |
| [deployment/](deployment/) | ESP32 MicroPython deployment package. |
| [datasheets/](datasheets/) | Component reference material. |

[Earlier technical project overview (PDF)](docs/Project-overview-controller-monitoring-1.pdf) — focuses on the controller prototype and predates the expanded monitoring documentation.

## Third-party projects

The monitoring system integrates existing software. I configured and deployed these components; I did not develop their upstream firmware or applications.

- [PVVX ATC MiThermometer](https://github.com/pvvx/ATC_MiThermometer) and [TelinkMiFlasher](https://pvvx.github.io/ATC_MiThermometer/TelinkMiFlasher.html)
- [ESPHome Bluetooth proxy](https://esphome.io/components/bluetooth_proxy/)
- [Home Assistant](https://www.home-assistant.io/)
- [Grafana](https://grafana.com/)
- VMware ESXi and Ubuntu Server
