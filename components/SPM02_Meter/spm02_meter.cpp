#include "spm02_meter.h"
#include "spm02_meter_registers.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"

namespace esphome {
namespace SPM02_meter {

static const char *const TAG = "SPM02_meter";

namespace helpers = modbus::helpers;

// The meter reports power in kW, kvar and kVA
static const float KILO = 1000.0f;

bool SPM02Meter::energy_due_() {
  const uint32_t now = millis();
  // Half a polling interval of tolerance, so that jitter does not skip a reading
  if (this->energy_published_ &&
      now - this->last_energy_publish_ + this->get_update_interval() / 2 < this->energy_update_interval_)
    return false;
  this->energy_published_ = true;
  this->last_energy_publish_ = now;
  return true;
}

void SPM02Meter::update_energy_(SPM02Phase &phase, float power, bool publish) {
  if (phase.energy_sensor_ == nullptr || std::isnan(power))
    return;
  const uint32_t now = millis();
  // Trapezoidal rule; the first reading only sets the time base
  if (!std::isnan(phase.last_power))
    phase.energy += (phase.last_power + power) / 2.0 * (now - phase.last_update) / 3600000.0;
  phase.last_power = power;
  phase.last_update = now;
  if (publish)
    phase.energy_sensor_->publish_state(phase.energy);
}

void SPM02Meter::on_read_input_registers(uint16_t start_address, std::span<const uint16_t> registers,
                                         modbus::ResponseStatus status) {
  if (!modbus::succeeded(status))
    return;  // the hub already logs exception responses

  if (registers.size() < SPM02_REGISTER_COUNT) {
    ESP_LOGW(TAG, "Meter 0x%02X: got %u registers, expected %u", this->address_,
             static_cast<unsigned>(registers.size()), SPM02_REGISTER_COUNT);
    return;
  }

  auto publish = [&](uint16_t offset, sensor::Sensor *sensor, float factor = 1.0f) {
    if (sensor == nullptr)
      return;
    auto value = helpers::value_at<helpers::SensorValueType::FP32>(registers, start_address,
                                                                   SPM02_REGISTER_START + offset);
    if (value)
      sensor->publish_state(*value * factor);
  };

  const bool publish_energy = this->energy_due_();

  for (uint8_t i = 0; i < 3; i++) {
    auto &phase = this->phases_[i];
    if (!phase.setup)
      continue;
    const uint16_t shift = i * 2;
    publish(SPM02_PHASE_1_VOLTAGE + shift, phase.voltage_sensor_);
    publish(SPM02_PHASE_1_CURRENT + shift, phase.current_sensor_);
    publish(SPM02_PHASE_1_ACTIVE_POWER + shift, phase.active_power_sensor_, KILO);
    publish(SPM02_PHASE_1_APPARENT_POWER + shift, phase.apparent_power_sensor_, KILO);
    publish(SPM02_PHASE_1_REACTIVE_POWER + shift, phase.reactive_power_sensor_, KILO);
    publish(SPM02_PHASE_1_POWER_FACTOR + shift, phase.power_factor_sensor_);
    if (auto power = helpers::value_at<helpers::SensorValueType::FP32>(
            registers, start_address, SPM02_REGISTER_START + SPM02_PHASE_1_ACTIVE_POWER + shift))
      this->update_energy_(phase, *power, publish_energy);
  }

  publish(SPM02_AVERAGE_L_TO_N_VOLTS, this->average_voltage_sensor_);
  publish(SPM02_AVERAGE_LINE_CURRENT, this->average_current_sensor_);
  publish(SPM02_UNBALANCE_LINE_CURRENT, this->unbalance_current_sensor_);
  publish(SPM02_TOTAL_LINE_CURRENT, this->total_current_sensor_);
  publish(SPM02_TOTAL_ACTIVE_POWER, this->total_power_sensor_, KILO);
  publish(SPM02_TOTAL_REACTIVE_POWER, this->total_reactive_power_sensor_, KILO);
  publish(SPM02_TOTAL_APPARENT_POWER, this->total_apparent_power_sensor_, KILO);
  publish(SPM02_TOTAL_POWER_FACTOR, this->total_power_factor_sensor_);
  publish(SPM02_FREQUENCY, this->frequency_sensor_);
  if (publish_energy) {
    publish(SPM02_IMPORT_ACTIVE_ENERGY, this->import_active_energy_sensor_);
    publish(SPM02_EXPORT_ACTIVE_ENERGY, this->export_active_energy_sensor_);
    publish(SPM02_TOTAL_ACTIVE_ENERGY, this->total_active_energy_sensor_);
  }
}

void SPM02Meter::update() { this->read_input_registers(SPM02_REGISTER_START, SPM02_REGISTER_COUNT); }

void SPM02Meter::dump_config() {
  ESP_LOGCONFIG(TAG, "SPM02 Meter:");
  ESP_LOGCONFIG(TAG, "  Address: 0x%02X", this->address_);
  for (uint8_t i = 0; i < 3; i++) {
    auto &phase = this->phases_[i];
    if (!phase.setup)
      continue;
    ESP_LOGCONFIG(TAG, "  Phase %c", i + 'A');
    LOG_SENSOR("    ", "Voltage", phase.voltage_sensor_);
    LOG_SENSOR("    ", "Current", phase.current_sensor_);
    LOG_SENSOR("    ", "Active Power", phase.active_power_sensor_);
    LOG_SENSOR("    ", "Apparent Power", phase.apparent_power_sensor_);
    LOG_SENSOR("    ", "Reactive Power", phase.reactive_power_sensor_);
    LOG_SENSOR("    ", "Power Factor", phase.power_factor_sensor_);
    LOG_SENSOR("    ", "Energy", phase.energy_sensor_);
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
