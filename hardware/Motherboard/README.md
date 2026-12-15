# Jet heater motherboard

The motherboard brings the ESP32 network interface and STM32 supervisor onto one PCB. The processors exchange commands and input readings over SPI. A separate heartbeat signal lets the STM32 check whether the ESP32 is still running, even between SPI transactions.

## Fabricated revision v0.2

![Top PCB view with rows of header pads for the ESP32 development board](../../docs/pcb-v02-top.png)

**Top.** The two long horizontal rows of pads just left of center accept the ESP32 development board.

![PCB viewed from underneath with the STM32 footprint and routed traces](../../docs/pcb-v02-bottom.png)

**Underside.** The square footprint left of center has 12 pads per side for the STM32L051C8T6. The view looks up at the board from below.

These illustrations were rendered from the [v0.2 Altium layout](printed/v0.2/PCB1.PcbDoc) using KiCad. Colors distinguish the two sides. Text and some auxiliary layers are omitted. Use the native Altium files for measurements, electrical review and manufacturing.

## Design files

| File | Purpose |
| --- | --- |
| [PCB_Project.PrjPcb](PCB_Project.PrjPcb) | Open the working design in Altium Designer. Some library references point outside this repository. |
| [Sheet2.SchDoc](Sheet2.SchDoc) and [PCB1.PcbDoc](PCB1.PcbDoc) | Review schematic connections and physical routing in the working revision. |
| [PCB_Project.BomDoc](PCB_Project.BomDoc) and [PCB_Project.OutJob](PCB_Project.OutJob) | Inspect the bill of materials and output configuration. |
| [Custom ESP32 library](libraries/ESP32-WROOM-32D/) and [PCB rules](rules/PCB1.RUL) | Edit the symbol and footprint, inspect the compiled library and review the exported design constraints. |

## Revision history

- [v0.1](printed/v0.1/) was fabricated. The [review notes](printed/v0.1/bugs.txt) flag ESP32 pin mapping and footprint errors.
- [v0.2](printed/v0.2/) was also fabricated. The empty issue log leaves those fixes unconfirmed. Check the [revision checklist](ROADMAP.md) before ordering another board.

The separate [I/O board](../IO%20Board/) is reserved for a future design. The [MCP23008 datasheet](../../datasheets/MCP23008-ESO.pdf) and [ESP32 pinout](../../datasheets/esp32.jpeg) are reference material.

[Project overview](../../README.md) · [Bench checks](../../docs/controller.md)
