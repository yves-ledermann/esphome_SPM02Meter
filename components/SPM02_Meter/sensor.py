from esphome.components.atm90e32.sensor import CONF_PHASE_A, CONF_PHASE_B, CONF_PHASE_C
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor, modbus
from esphome.const import (
    CONF_ACTIVE_POWER,
    CONF_APPARENT_POWER,
    CONF_CURRENT,
    CONF_DEVICE_ID,
    CONF_ENERGY,
    CONF_EXPORT_ACTIVE_ENERGY,
    CONF_TOTAL_POWER,
    CONF_FREQUENCY,
    CONF_ID,
    CONF_IMPORT_ACTIVE_ENERGY,
    CONF_NAME,
    CONF_POWER_FACTOR,
    CONF_REACTIVE_POWER,
    CONF_VOLTAGE,
    DEVICE_CLASS_CURRENT,
    DEVICE_CLASS_ENERGY,
    DEVICE_CLASS_POWER,
    DEVICE_CLASS_POWER_FACTOR,
    DEVICE_CLASS_VOLTAGE,
    ICON_CURRENT_AC,
    STATE_CLASS_MEASUREMENT,
    STATE_CLASS_TOTAL_INCREASING,
    UNIT_AMPERE,
    UNIT_HERTZ,
    UNIT_KILOWATT_HOURS,
    UNIT_VOLT,
    UNIT_VOLT_AMPS,
    UNIT_VOLT_AMPS_REACTIVE,
    UNIT_WATT,
    UNIT_PERCENT,
)

AUTO_LOAD = ["modbus"]
CODEOWNERS = ["@yves-ledermann"]

CONF_ALL_SENSORS = "all_sensors"
CONF_AVERAGE_VOLTAGE = "average_voltage"
CONF_ENERGY_UPDATE_INTERVAL = "energy_update_interval"
CONF_AVERAGE_CURRENT = "average_current"
CONF_UNBALANCE_CURRENT = "unbalance_current"
CONF_TOTAL_CURRENT = "total_current"
CONF_TOTAL_APPARENT_POWER = "total_apparent_power"
CONF_TOTAL_REACTIVE_POWER = "total_reactive_power"
CONF_TOTAL_POWER_FACTOR = "total_power_factor"
CONF_TOTAL_ACTIVE_ENERGY = "total_active_energy"

spm02_meter_ns = cg.esphome_ns.namespace("SPM02_meter")
SPM02Meter = spm02_meter_ns.class_("SPM02Meter", cg.PollingComponent, modbus.ModbusClientDevice)

PHASE_SENSORS = {
    CONF_VOLTAGE: sensor.sensor_schema(
        unit_of_measurement=UNIT_VOLT,
        accuracy_decimals=2,
        device_class=DEVICE_CLASS_VOLTAGE,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_CURRENT: sensor.sensor_schema(
        unit_of_measurement=UNIT_AMPERE,
        accuracy_decimals=3,
        device_class=DEVICE_CLASS_CURRENT,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_ACTIVE_POWER: sensor.sensor_schema(
        unit_of_measurement=UNIT_WATT,
        accuracy_decimals=2,
        device_class=DEVICE_CLASS_POWER,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_APPARENT_POWER: sensor.sensor_schema(
        unit_of_measurement=UNIT_VOLT_AMPS,
        accuracy_decimals=2,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_REACTIVE_POWER: sensor.sensor_schema(
        unit_of_measurement=UNIT_VOLT_AMPS_REACTIVE,
        accuracy_decimals=2,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_POWER_FACTOR: sensor.sensor_schema(
        accuracy_decimals=3,
        device_class=DEVICE_CLASS_POWER_FACTOR,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_ENERGY: sensor.sensor_schema(
        unit_of_measurement=UNIT_KILOWATT_HOURS,
        accuracy_decimals=3,
        device_class=DEVICE_CLASS_ENERGY,
        state_class=STATE_CLASS_TOTAL_INCREASING,
    ),
}

SENSORS = {
    CONF_AVERAGE_VOLTAGE: sensor.sensor_schema(
        unit_of_measurement=UNIT_VOLT,
        accuracy_decimals=2,
        device_class=DEVICE_CLASS_VOLTAGE,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_AVERAGE_CURRENT: sensor.sensor_schema(
        unit_of_measurement=UNIT_AMPERE,
        accuracy_decimals=3,
        device_class=DEVICE_CLASS_CURRENT,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_UNBALANCE_CURRENT: sensor.sensor_schema(
        unit_of_measurement=UNIT_PERCENT,
        accuracy_decimals=2,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_TOTAL_CURRENT: sensor.sensor_schema(
        unit_of_measurement=UNIT_AMPERE,
        accuracy_decimals=3,
        device_class=DEVICE_CLASS_CURRENT,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_TOTAL_APPARENT_POWER: sensor.sensor_schema(
        unit_of_measurement=UNIT_VOLT_AMPS,
        accuracy_decimals=2,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_TOTAL_REACTIVE_POWER: sensor.sensor_schema(
        unit_of_measurement=UNIT_VOLT_AMPS_REACTIVE,
        accuracy_decimals=2,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_TOTAL_POWER_FACTOR: sensor.sensor_schema(
        accuracy_decimals=3,
        device_class=DEVICE_CLASS_POWER_FACTOR,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_FREQUENCY: sensor.sensor_schema(
        unit_of_measurement=UNIT_HERTZ,
        icon=ICON_CURRENT_AC,
        accuracy_decimals=2,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_TOTAL_POWER: sensor.sensor_schema(
        unit_of_measurement=UNIT_WATT,
        accuracy_decimals=3,
        device_class=DEVICE_CLASS_POWER,
        state_class=STATE_CLASS_MEASUREMENT,
    ),
    CONF_IMPORT_ACTIVE_ENERGY: sensor.sensor_schema(
        unit_of_measurement=UNIT_KILOWATT_HOURS,
        accuracy_decimals=2,
        device_class=DEVICE_CLASS_ENERGY,
        state_class=STATE_CLASS_TOTAL_INCREASING,
    ),
    CONF_EXPORT_ACTIVE_ENERGY: sensor.sensor_schema(
        unit_of_measurement=UNIT_KILOWATT_HOURS,
        accuracy_decimals=2,
        device_class=DEVICE_CLASS_ENERGY,
        state_class=STATE_CLASS_TOTAL_INCREASING,
    ),
    CONF_TOTAL_ACTIVE_ENERGY: sensor.sensor_schema(
        unit_of_measurement=UNIT_KILOWATT_HOURS,
        accuracy_decimals=2,
        device_class=DEVICE_CLASS_ENERGY,
        state_class=STATE_CLASS_TOTAL_INCREASING,
    ),
}

PHASE_SCHEMA = cv.Schema(
    {cv.Optional(sensor): schema for sensor, schema in PHASE_SENSORS.items()}
)


# Names used by all_sensors
PHASES = {CONF_PHASE_A: "A", CONF_PHASE_B: "B", CONF_PHASE_C: "C"}

PHASE_SENSOR_NAMES = {
    CONF_VOLTAGE: "Voltage",
    CONF_CURRENT: "Current",
    CONF_ACTIVE_POWER: "Power",
    CONF_REACTIVE_POWER: "Reactive Power",
    CONF_APPARENT_POWER: "Apparent Power",
    CONF_POWER_FACTOR: "Power Factor",
    CONF_ENERGY: "Energy",
}

SENSOR_NAMES = {
    CONF_AVERAGE_VOLTAGE: "Average Voltage L to N",
    CONF_AVERAGE_CURRENT: "Average Current",
    CONF_UNBALANCE_CURRENT: "Unbalance Current",
    CONF_TOTAL_CURRENT: "Total Current",
    CONF_TOTAL_POWER: "Total Power",
    CONF_TOTAL_REACTIVE_POWER: "Total Reactive Power",
    CONF_TOTAL_APPARENT_POWER: "Total Apparent Power",
    CONF_TOTAL_POWER_FACTOR: "Total Powerfactor",
    CONF_FREQUENCY: "Frequency",
    CONF_IMPORT_ACTIVE_ENERGY: "Import Active Energy",
    CONF_EXPORT_ACTIVE_ENERGY: "Export Active Energy",
    CONF_TOTAL_ACTIVE_ENERGY: "Total Active Energy",
}


def _add_sensors(config, names, prefix, create, device_id):
    """Fill in missing sensors and names, and hand the meter's device to every sensor."""
    for key, label in names.items():
        if key not in config and not create:
            continue
        options = config.get(key) or {}
        if not isinstance(options, dict):
            continue  # left for the schema to report
        options = dict(options)
        if create and CONF_ID not in options:
            options.setdefault(CONF_NAME, f"{prefix}{label}")
        if device_id is not None:
            options.setdefault(CONF_DEVICE_ID, device_id)
        config[key] = options


def _expand_sensors(config):
    """Apply all_sensors, name and device_id before the sensors are validated."""
    if not isinstance(config, dict):
        return config
    config = dict(config)
    create = cv.boolean(config.get(CONF_ALL_SENSORS, False))
    name = config.get(CONF_NAME)
    device_id = config.get(CONF_DEVICE_ID)
    if name is not None and not create:
        raise cv.Invalid(f"'{CONF_NAME}' needs '{CONF_ALL_SENSORS}: true'", [CONF_NAME])

    _add_sensors(config, SENSOR_NAMES, f"{name} " if name else "", create, device_id)
    for phase, letter in PHASES.items():
        if phase not in config and not create:
            continue
        phase_config = config.get(phase) or {}
        if not isinstance(phase_config, dict):
            continue
        phase_config = dict(phase_config)
        prefix = f"{name}-{letter} " if name else f"{letter} "
        _add_sensors(phase_config, PHASE_SENSOR_NAMES, prefix, create, device_id)
        config[phase] = phase_config
    return config


CONFIG_SCHEMA = cv.All(
    _expand_sensors,
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(SPM02Meter),
            cv.Optional(CONF_ALL_SENSORS, default=False): cv.boolean,
            cv.Optional(CONF_NAME): cv.string_strict,
            cv.Optional(CONF_DEVICE_ID): cv.sub_device_id,
            cv.Optional(CONF_ENERGY_UPDATE_INTERVAL): cv.positive_time_period_milliseconds,
            cv.Optional(CONF_PHASE_A): PHASE_SCHEMA,
            cv.Optional(CONF_PHASE_B): PHASE_SCHEMA,
            cv.Optional(CONF_PHASE_C): PHASE_SCHEMA,
        }
    )
    .extend(
        {cv.Optional(sensor_name): schema for sensor_name, schema in SENSORS.items()}
    )
    .extend(cv.polling_component_schema("10s")) # 10s Update intervall
    .extend(modbus.modbus_device_schema(0x01)), # Modbus Address 1
)


def _final_validate(config):
    modbus.final_validate_modbus_device("SPM02_Meter", role="client")(config)
    return config


FINAL_VALIDATE_SCHEMA = _final_validate


async def to_code(config):
    var = await modbus.new_modbus_client_component(config)

    if CONF_ENERGY_UPDATE_INTERVAL in config:
        cg.add(var.set_energy_update_interval(config[CONF_ENERGY_UPDATE_INTERVAL]))

    for name in SENSORS:
        if name in config:
            sens = await sensor.new_sensor(config[name])
            cg.add(getattr(var, f"set_{name}_sensor")(sens))

    for i, phase in enumerate(PHASES):
        if phase not in config:
            continue

        phase_config = config[phase]
        for sensor_type in PHASE_SENSORS:
            if sensor_type in phase_config:
                sens = await sensor.new_sensor(phase_config[sensor_type])
                cg.add(getattr(var, f"set_{sensor_type}_sensor")(i, sens))
