#include "spm02_meter.h"
#include "spm02_meter_registers.h"
#include "esphome/core/log.h"

namespace esphome {
namespace SPM02_meter {

static const char *const TAG = "SPM02_meter";

static const uint8_t MODBUS_CMD_READ_IN_REGISTERS = 0x04;
static const uint8_t MODBUS_REGISTER_COUNT = 60;  // 16-bit registers
static const uint16_t MODBUS_REGISTER_START = 1000;  // Start Address

void SPM02Meter::on_modbus_data(const std::vector<uint8_t> &data) {
  if (data.size() < MODBUS_REGISTER_COUNT * 2) {
    ESP_LOGW(TAG, "Invalid size for SPM02_meter!");
    return;
  }

  auto meter_get_float = [&](size_t i) -> float {
    uint32_t temp = encode_uint32(data[i], data[i + 1], data[i + 2], data[i + 3]);
    float f;
    memcpy(&f, &temp, sizeof(f));
    return f;
  };

  for (uint8_t i = 0; i < 3; i++) {
    auto phase = this->phases_[i];
    if (!phase.setup)
      continue;

    float voltage = meter_get_float(SPM02_PHASE_1_VOLTAGE * 2 + (i * 4));
    float current = meter_get_float(SPM02_PHASE_1_CURRENT * 2 + (i * 4));
    float active_power = meter_get_float(SPM02_PHASE_1_ACTIVE_POWER * 2 + (i * 4))*1000;
    float reactive_power = meter_get_float(SPM02_PHASE_1_REACTIVE_POWER * 2 + (i * 4))*1000;
    float apparent_power = meter_get_float(SPM02_PHASE_1_APPARENT_POWER * 2 + (i * 4))*1000;
    float power_factor = meter_get_float(SPM02_PHASE_1_POWER_FACTOR * 2 + (i * 4));

    ESP_LOGD(
        TAG,
        "SDMMeter Phase %c: V=%.3f V, I=%.3f A, Active P=%.3f W, Apparent P=%.3f VA, Reactive P=%.3f var, PF=%.3f ",
        i + 'A', voltage, current, active_power, apparent_power, reactive_power, power_factor);

    if (phase.voltage_sensor_ != nullptr)
      phase.voltage_sensor_->publish_state(voltage);
    if (phase.current_sensor_ != nullptr)
      phase.current_sensor_->publish_state(current);
    if (phase.active_power_sensor_ != nullptr)
      phase.active_power_sensor_->publish_state(active_power);
    if (phase.apparent_power_sensor_ != nullptr)
      phase.apparent_power_sensor_->publish_state(apparent_power);
    if (phase.reactive_power_sensor_ != nullptr)
      phase.reactive_power_sensor_->publish_state(reactive_power);
    if (phase.power_factor_sensor_ != nullptr)
      phase.power_factor_sensor_->publish_state(power_factor);
  }

  float average_voltage = meter_get_float(SPM02_AVERAGE_L_TO_N_VOLTS * 2);
  float average_current = meter_get_float(SPM02_AVERAGE_LINE_CURRENT * 2);
  float unbalance_current = meter_get_float(SPM02_UNBALANCE_LINE_CURRENT * 2);
  float total_current = meter_get_float(SPM02_TOTAL_LINE_CURRENT * 2);
  float total_power = meter_get_float(SPM02_TOTAL_ACTIVE_POWER * 2)*1000.0;
  float total_reactive_power = meter_get_float(SPM02_TOTAL_REACTIVE_POWER * 2)*1000.0;
  float total_apparent_power = meter_get_float(SPM02_TOTAL_APPARENT_POWER * 2)*1000.0;
  float total_power_factor = meter_get_float(SPM02_TOTAL_POWER_FACTOR * 2);
  float frequency = meter_get_float(SPM02_FREQUENCY * 2);

  // ESP_LOGD(TAG, "SPM02Meter: F=%.3f Hz, T-Rp=%.3f Wh, T-Ap=%.3f Wh, T.P=%.3f W",
  //          frequency, import_active_energy, export_active_energy,
  //          total_power);

  float import_active_energy = meter_get_float(SPM02_IMPORT_ACTIVE_ENERGY * 2);
  float export_active_energy = meter_get_float(SPM02_EXPORT_ACTIVE_ENERGY * 2);
  float total_active_energy = meter_get_float(SPM02_TOTAL_ACTIVE_ENERGY * 2);

  ESP_LOGD(TAG, "SPM02Meter: Im.A.E=%.3f kWh, Ex.A.E=%.3f kWh, T.A.E=%.3f kWh",
           import_active_energy, export_active_energy, total_active_energy);


  if (this->average_voltage_sensor_ != nullptr)
    this->average_voltage_sensor_->publish_state(average_voltage);
  if (this->average_current_sensor_ != nullptr)
    this->average_current_sensor_->publish_state(average_current);
  if (this->unbalance_current_sensor_ != nullptr)
    this->unbalance_current_sensor_->publish_state(unbalance_current);
  if (this->total_current_sensor_ != nullptr)
    this->total_current_sensor_->publish_state(total_current);
  if (this->total_power_sensor_ != nullptr)
    this->total_power_sensor_->publish_state(total_power);
  if (this->total_reactive_power_sensor_ != nullptr)
    this->total_reactive_power_sensor_->publish_state(total_reactive_power);
  if (this->total_apparent_power_sensor_ != nullptr)
    this->total_apparent_power_sensor_->publish_state(total_apparent_power);
  if (this->total_power_factor_sensor_ != nullptr)
    this->total_power_factor_sensor_->publish_state(total_power_factor);
  if (this->frequency_sensor_ != nullptr)
    this->frequency_sensor_->publish_state(frequency);
  if (this->import_active_energy_sensor_ != nullptr)
    this->import_active_energy_sensor_->publish_state(import_active_energy);
  if (this->export_active_energy_sensor_ != nullptr)
    this->export_active_energy_sensor_->publish_state(export_active_energy);
  if (this->total_active_energy_sensor_ != nullptr)
    this->total_active_energy_sensor_->publish_state(total_active_energy);
}

void SPM02Meter::update() { this->send(MODBUS_CMD_READ_IN_REGISTERS, MODBUS_REGISTER_START, MODBUS_REGISTER_COUNT); }
void SPM02Meter::dump_config() {
  ESP_LOGCONFIG(TAG, "SPM02 Meter:");
  ESP_LOGCONFIG(TAG, "  Address: 0x%02X", this->address_);
  for (uint8_t i = 0; i < 3; i++) {
    auto phase = this->phases_[i];
    if (!phase.setup)
      continue;
    ESP_LOGCONFIG(TAG, "  Phase %c", i + 'A');
    LOG_SENSOR("    ", "Voltage", phase.voltage_sensor_);
    LOG_SENSOR("    ", "Current", phase.current_sensor_);
    LOG_SENSOR("    ", "Active Power", phase.active_power_sensor_);
    LOG_SENSOR("    ", "Apparent Power", phase.apparent_power_sensor_);
    LOG_SENSOR("    ", "Reactive Power", phase.reactive_power_sensor_);
    LOG_SENSOR("    ", "Power Factor", phase.power_factor_sensor_);
  }
  LOG_SENSOR("  ", "Average Voltage", this->average_voltage_sensor_);
  LOG_SENSOR("  ", "Average Current", this->average_current_sensor_);
  LOG_SENSOR("  ", "Unbalance Current", this->unbalance_current_sensor_);
  LOG_SENSOR("  ", "Total Current", this->total_current_sensor_);
  LOG_SENSOR("  ", "Total Power", this->total_power_sensor_);
  LOG_SENSOR("  ", "Total Apparent Power", this->total_apparent_power_sensor_);
  LOG_SENSOR("  ", "Total Reactive Power", this->total_reactive_power_sensor_);
  LOG_SENSOR("  ", "Total Power Factor", this->total_power_factor_sensor_);
  LOG_SENSOR("  ", "Frequency", this->frequency_sensor_);

  LOG_SENSOR("  ", "Import Active Energy", this->import_active_energy_sensor_);
  LOG_SENSOR("  ", "Export Active Energy", this->export_active_energy_sensor_);
  LOG_SENSOR("  ", "Total Active Energy", this->total_active_energy_sensor_);
}

}  // namespace SPM02Meter
}  // namespace esphome
