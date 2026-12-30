# ESPHome custom component BITUO Technik SPM02 Energy Meters

This is a custom component to support the BITUO Technik SPM02 Energy Meters (the modbus version)
* SPM02-D1M1
* SPM02-U1M1
* SPM02-D2M1
* SPM02-U2M1

[Bituo-Technik.com](https://www.bituo-technik.com/product/spm02-3pn-63a/)


Tested with ESPHome 2026.12.3. The component uses the `ModbusClientDevice` API, which replaces the
`ModbusDevice` class that ESPHome removes in 2027.2.0. Older ESPHome releases without this API need an
earlier commit of this repository.

## Short configuration

`all_sensors: true` creates all 33 sensors of a meter with default names. With `device_id` they belong to a
sub-device, so Home Assistant shows one device per meter. See [example.yaml](../../docs/SPM02_Meter/example.yaml)
for a complete configuration.

```yaml
esphome:
  devices:
    - id: pm101
      name: "powermeter 101"
      relation: via

sensor:
  - platform: SPM02_Meter
    address: 101
    device_id: pm101
    all_sensors: true
```

| Option | Default | Meaning |
| --- | --- | --- |
| `address` | `1` | Modbus address of the meter |
| `all_sensors` | `false` | Create every sensor that is not listed |
| `device_id` | none | Sub-device for all sensors of this meter |
| `name` | none | Prefix for the created names, e.g. `"101"` gives `101 Total Power` and `101-A Power`. Needs `all_sensors`. Use it when there is no `device_id`. |
| `update_interval` | `10s` | Polling interval |
| `energy_update_interval` | every reading | Send the energy sensors at most this often. The meter is still read with `update_interval`. |

Any sensor can still be listed to change it. The rest is created as usual:

```yaml
sensor:
  - platform: SPM02_Meter
    address: 101
    device_id: pm101
    all_sensors: true
    total_power:
      name: "Heat pump power"
      filters:
        - throttle_average: 30s
```

## Selecting sensors

Without `all_sensors` only the listed sensors are created, as in earlier versions:

```yaml
sensor:
  - platform: SPM02_Meter
    address: 101
    total_power:
      name: "101 Total Power"
    phase_a:
      active_power:
        name: "101-A Power"
      energy:
        name: "101-A Energy"
```

- Meter: `average_voltage`, `average_current`, `unbalance_current`, `total_current`, `total_power`,
  `total_reactive_power`, `total_apparent_power`, `total_power_factor`, `frequency`, `import_active_energy`,
  `export_active_energy`, `total_active_energy`
- `phase_a`, `phase_b`, `phase_c`: `voltage`, `current`, `active_power`, `reactive_power`, `apparent_power`,
  `power_factor`, `energy`

`energy` per phase is integrated from the active power, because the meter only counts the total. It starts at 0
after every restart.
