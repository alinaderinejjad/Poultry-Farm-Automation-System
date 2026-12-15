# ESP32 network interface and display

The ESP32 runs a MicroPython application that connects Wi-Fi clients to the STM32 heater controller. It hosts an HTTP server, polls physical inputs over SPI and refreshes a 128 × 64 SSD1306 OLED over I²C. A dedicated output toggles the heartbeat monitored by the STM32.

## What the interface reports

| Route | Behavior in [main.py](main.py) |
| --- | --- |
| `POST /login` | Checks the supplied credentials. Each subsequent request also requires credentials. |
| `GET /status` | Returns cached input readings and requested output values. |
| `POST /relay` | Updates recognized output values for the next SPI cycle. An acknowledgment does not establish that the heater started. |

The OLED’s **Jet** line displays the requested command. The separate `jet_status` and `jet_fault` inputs represent heater feedback. Timer callbacks set flags so the main loop can rotate through SPI transfers, display updates, indicators and error checks. This means the displayed state and the latest physical inputs can differ.

## Bench setup

Follow the [MicroPython package guide](../../deployment/) and [configuration instructions](../../docs/controller.md). The server reads `user` and `pass` from a JSON body, even for GET. Some clients drop GET bodies. Use an isolated test network because HTTP carries credentials in clear text.

![ESP32 development board reference showing GPIO numbers and alternate functions](../../datasheets/esp32.jpeg)

*Development board reference. Check the actual board revision against the [motherboard design](../../hardware/Motherboard/) before wiring.*

| Connection | ESP32 GPIO |
| --- | --- |
| SPI mode 0 at 10 kHz | Clock 14, MOSI 13, MISO 12, chip select 15 |
| I²C display at 100 kHz | SCL 5, SDA 4 |
| STM32 heartbeat | 22 |

[boot.py](boot.py) and [softboot.py](softboot.py) are empty placeholders. MicroPython runs `boot.py` during startup. Calling `softboot.py` requires an explicit import or invocation. [spi_sample.py](spi_sample.py) sends single bytes for isolated link testing. The controller application uses three-byte frames. Check the COM port and sync exclusions in [Pymakr](pymakr.conf) before transferring files.

## Next development cycle

From the [original specification](notes/bug%20fix%20and%20spec%20implementation.txt) and [program notes](notes/readme.txt). Items include partial implementations that need verification.

- [ ] Check whether an SPI read returns the current channel or the previous reply. Alternate two inputs held at opposite levels and compare each response with the requested channel. This is an open question after a successful communication test. See [read timing](../../docs/controller.md#review-before-connecting-loads).
- [ ] Distinguish Wi-Fi loss (1), server heartbeat loss (2), heater board fault (3) and command rejection (4). Reconcile code 5 with the STM32 rejection comment in main.py.
- [ ] Check the alarm buzzer. Implement short press to acknowledge, long press to reboot and interrupt-driven reset handling. Log both actions.
- [ ] Verify server heartbeat detection separately from the local GPIO heartbeat. Display faults, request thermostat fallback and log the transition.
- [ ] Isolate failures in the main loop, recover Wi-Fi and test crash recovery. Buffer events locally while offline and report outages after recovery.
- [ ] Verify status responses use logical names. Centralize mappings for heater, active and network indicators, fault LED and siren. Resolve the shared GPIO 25 assignment.
- [ ] Confirm the proposed indicator scheme. Red signals faults, blue server heartbeat, green unit heartbeat, yellow heater activity and flashing purple authenticated traffic.
- [ ] Plan authenticated OTA updates and recovery. Review redundant power for the STM32L0 supervisor. Leave ADC1 channel 0 on GPIO 36 deferred.

[STM32 supervisor](../stm32/) · [Project overview](../../README.md)
