# Grafana and remote monitoring

[Monitoring overview](../README.md)

I installed Grafana on an Ubuntu Server virtual machine running on the same ESXi host as Home Assistant. I used Grafana to view the environmental measurements collected by Home Assistant. This gave me a separate visualisation layer for temperature and humidity monitoring.

I subscribed to a static public IP address from my Internet service provider so I could access the monitoring dashboard remotely. The exact public address, network configuration and credentials are not included in this repository.

The original Grafana dashboard export and data-source configuration are not available. I have therefore not included a simulated dashboard or specified a database engine in this documentation.

For a new deployment, remote access should use authenticated, encrypted connections, preferably through a VPN or a properly configured HTTPS gateway. The prototype heater controller's HTTP endpoint should not be exposed directly to the Internet. These are recommendations for a new deployment, not claims about the historical security configuration.

## References

- [Grafana documentation](https://grafana.com/docs/grafana/latest/)
- [Ubuntu Server documentation](https://documentation.ubuntu.com/server/)
