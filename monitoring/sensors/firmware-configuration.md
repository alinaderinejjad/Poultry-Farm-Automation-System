# Bluetooth temperature and humidity sensors

[Monitoring overview](../README.md)

I used Xiaomi Mijia Bluetooth temperature and humidity sensors in the poultry house. To make their measurements compatible with the monitoring setup, I flashed alternative firmware and configured the sensors using the PVVX project.

I used Chrome to connect to the sensors through the browser-based TelinkMiFlasher. After updating and configuring the firmware, I used the ESP32 running ESPHome to receive and forward their Bluetooth traffic into the monitoring network.

The PVVX firmware and flashing tool are third-party work. My contribution was selecting, configuring and integrating the devices into the farm monitoring system.

The exact Mijia hardware revision, firmware release and advertising mode are not documented here. They should be checked before attempting to reproduce the setup. The original sensor settings are not available in this repository.

## References

- [PVVX ATC MiThermometer source and documentation](https://github.com/pvvx/ATC_MiThermometer)
- [TelinkMiFlasher](https://pvvx.github.io/ATC_MiThermometer/TelinkMiFlasher.html)
