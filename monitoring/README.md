# Environmental monitoring

[Back to project overview](../README.md)

I built the monitoring system to view temperature and humidity inside the poultry house without having to be physically present at the farm. Rather than developing every component from scratch, I combined commercial sensors, an ESP32 proxy, the farm's IP network and a self-hosted server stack.

## Data path

```mermaid
flowchart LR
    S["Mijia sensors"] -->|BLE| P["ESPHome proxy"]
    P -->|Wi-Fi| A["Access point"]
    A --> N["Local IP network"]
    N --> H["Home Assistant VM"]
    H --> D["Data source"]
    D --> G["Grafana on Ubuntu VM"]
    G --- R["Remote viewing"]
```

Both server VMs ran on the same VMware ESXi host. The diagram is logical: the original data-source settings and its hosting location are not documented here.

| Layer | Component | Function |
| --- | --- | --- |
| Sensing | Xiaomi Mijia with PVVX firmware | Temperature and relative humidity measurements |
| Edge gateway | Separate ESP32 with ESPHome | Bluetooth traffic forwarding |
| Network | Poultry-house Wi-Fi access point | Connection to the farm IP network |
| Collection | Home Assistant VM | Sensor data ingestion |
| Visualisation | Grafana on Ubuntu VM | Environmental dashboards |
| Remote access | Static public IP subscription | Off-site viewing over the Internet |

## Design approach

I kept the sensing devices separate from the IP networking layer. A single Bluetooth proxy provided a path from nearby low-power sensors to the server, so individual sensors did not need a Wi-Fi connection. On the server side I used virtualisation to run data collection and visualisation as distinct services on one physical host. The virtual machines provide logical separation, not physical redundancy.

The environmental monitoring system was deployed and used for remote viewing. It is documented separately from the custom ESP32/STM32 heater prototype; integration of that prototype with Home Assistant is not claimed as completed.

## Documentation

- [Sensor firmware and configuration](sensors/firmware-configuration.md)
- [ESPHome Bluetooth proxy](esphome/README.md)
- [Home Assistant VM](home-assistant/README.md)
- [Grafana and remote access](grafana/README.md)

The original deployment configuration is not available in this repository. The proxy YAML is an illustrative reconstruction, not the file used at the farm. Real network identifiers, keys and passwords are not published.
