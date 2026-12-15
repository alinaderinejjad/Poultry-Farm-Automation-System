# Motherboard revision checklist

Review the [original design notes](notes/notes.txt) alongside this checklist.

## Before the next layout

- [ ] Resolve the v0.1 ESP pin mapping and footprint issues. Check symbol pin numbers against PCB pads for every custom part, print footprints at 1:1 and compare them with physical parts.
- [ ] Standardize names and add a 2 × 5 STM32 programming header.
- [ ] Review noise suppression, AC input connectors and fault input compatibility across heater types and voltages.
- [ ] Review the heater connector for continuity feedback. Compare the operating signal with the requested state and report mismatches.
- [ ] Verify watchdog behavior and independent thermostat operation during controller failure and power loss. An MCU timeout alone cannot cover loss of power.
- [ ] Scope a separate alarm center with a segmented alarm-code display.

## Altium resources

Open the [library package](libraries/ESP32-WROOM-32D/ESP-WROOM-32D.LibPkg) to edit the schematic symbol and footprint. The compiled IntLib is in the package output folder. Review the [exported rules](rules/PCB1.RUL) against the intended fabricator's limits before importing them and running a design rule check.

[Printed v0.1](printed/v0.1/) records ESP pin and footprint problems. The project owner verified that the two copies represent the same design. The standalone PCB1.PcbDoc is retained. [Printed v0.2](printed/v0.2/) has an empty bugs file, so resolution remains unconfirmed. Keep these snapshots separate from the active PCB1.PcbDoc.
