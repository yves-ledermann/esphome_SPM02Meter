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

```yaml

external_components:
# use all components from a local folder
  - source:
      type: local
      path: custom_components

uart:
  tx_pin: GPIO4
  rx_pin: GPIO5
  baud_rate: 38400
  #debug:

sensor:

# 101 - 
  - platform: SPM02_Meter
    address: 101
    
    average_voltage:
      name: "101 Average Voltage L to N"
    average_current:
      name: "101 Average Current"
    unbalance_current:
      name: "101 Unbalance Current"
    total_current:
      name: "101 Total Current"
    total_power:
      name: "101 Total Power"
    total_reactive_power:
      name: "101 Total Reactive Power"   
    total_apparent_power:
      name: "101 Total Apparent Power"
    total_power_factor:
      name: "101 Total Powerfactor"
    frequency:
      name: "101 Frequency"

    import_active_energy:
      name: "101 Import Active Energy"
    export_active_energy:
      name: "101 Export Active Energy"
    total_active_energy:
      name: "101 Total Active Energy"

    phase_a:
      voltage:
        name: "101-A Voltage"
      current:
        name: "101-A Current"
      active_power:
        name: "101-A Power"
      reactive_power:
        name: "101-A Reactive Power"
      apparent_power:
        name: "101-A Apparent Power"
      power_factor:
        name: "101-A Power Factor"

    phase_b:
      voltage:
        name: "101-B Voltage"
      current:
        name: "101-B Current"
      active_power:
        name: "101-B Power"
      reactive_power:
        name: "101-B Reactive Power"
      apparent_power:
        name: "101-B Apparent Power"
      power_factor:
        name: "101-B Power Factor"

    phase_c:
      voltage:
        name: "101-C Voltage"
      current:
        name: "101-C Current"
      active_power:
        name: "101-C Power"
      reactive_power:
        name: "101-C Reactive Power"
      apparent_power:
        name: "101-C Apparent Power"
      power_factor:
        name: "101-C Power Factor"

```