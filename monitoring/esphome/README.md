# ESPHome Bluetooth proxy

[Monitoring overview](../README.md)

I installed a separate ESP32 board inside the poultry house as a Bluetooth-to-IP gateway. It ran ESPHome and connected over Wi-Fi to the local access point. Home Assistant received Bluetooth traffic through this proxy, extending its Bluetooth reach to the poultry house.

This board is independent of the ESP32 on the custom heater controller. Its role is environmental monitoring rather than actuator control.

## Configuration reference

[bluetooth-proxy.example.yaml](bluetooth-proxy.example.yaml) is a representative configuration for a generic ESP32 board, reconstructed for documentation. It is not the original deployment file and has not been built or tested against the original hardware. Select the actual board and ESPHome release before use. Copy [secrets.example.yaml](secrets.example.yaml) to a private local `secrets.yaml` and supply your own values. Generate an appropriate API encryption key (32 random bytes encoded in Base64) instead of using the placeholder.

The example uses the ESP32 BLE tracker and Bluetooth proxy components to forward advertisements through the ESPHome native API. The exact original sensor advertising and scan settings are not known.

## References

- [ESPHome Bluetooth proxy documentation](https://esphome.io/components/bluetooth_proxy/)
- [ESPHome ESP32 BLE tracker](https://esphome.io/components/esp32_ble_tracker/)
- [Official Bluetooth proxy configurations](https://github.com/esphome/bluetooth-proxies)
