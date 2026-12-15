# Home Assistant on VMware ESXi

[Monitoring overview](../README.md)

I ran Home Assistant in a virtual machine on a VMware ESXi hypervisor connected to the farm's IP network. Home Assistant received the Bluetooth sensor data through the ESPHome proxy installed in the poultry house.

I used a second virtual machine on the same physical host, running Ubuntu Server, for Grafana. This kept the sensor collection and dashboard services logically separated while using the existing server infrastructure.

The original VM resource allocations, Home Assistant version, integration configuration and exact data-source settings are not available in this documentation. No specific database, retention policy or data export protocol is assumed.

The virtualised monitoring stack was used for environmental measurements. The custom heater controller's network interface is documented separately; an integrated Home Assistant control loop is not presented as implemented.

## References

- [Home Assistant](https://www.home-assistant.io/)
- [ESPHome integration](https://www.home-assistant.io/integrations/esphome/)
- [Bluetooth integration](https://www.home-assistant.io/integrations/bluetooth/)
