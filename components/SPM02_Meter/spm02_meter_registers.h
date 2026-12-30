#pragma once

namespace esphome {
namespace SPM02_meter {

// First input register of the measurement block and its length in 16-bit registers (30 float values).
static const uint16_t SPM02_REGISTER_START = 1000;
static const uint16_t SPM02_REGISTER_COUNT = 60;

// Register offsets relative to SPM02_REGISTER_START

static const uint16_t SPM02_PHASE_1_VOLTAGE = 0x0000;
static const uint16_t SPM02_PHASE_2_VOLTAGE = 0x0002;
static const uint16_t SPM02_PHASE_3_VOLTAGE = 0x0004;

static const uint16_t SPM02_PHASE_1_CURRENT = 0x0006;
static const uint16_t SPM02_PHASE_2_CURRENT = 0x0008;
static const uint16_t SPM02_PHASE_3_CURRENT = 0x000A;

static const uint16_t SPM02_PHASE_1_ACTIVE_POWER = 0x000C;
static const uint16_t SPM02_PHASE_2_ACTIVE_POWER = 0x000E;
static const uint16_t SPM02_PHASE_3_ACTIVE_POWER = 0x0010;

static const uint16_t SPM02_PHASE_1_REACTIVE_POWER = 0x0012;
static const uint16_t SPM02_PHASE_2_REACTIVE_POWER = 0x0014;
static const uint16_t SPM02_PHASE_3_REACTIVE_POWER = 0x0016;

static const uint16_t SPM02_PHASE_1_APPARENT_POWER = 0x0018;
static const uint16_t SPM02_PHASE_2_APPARENT_POWER = 0x001A;
static const uint16_t SPM02_PHASE_3_APPARENT_POWER = 0x001C;

static const uint16_t SPM02_PHASE_1_POWER_FACTOR = 0x001E;
static const uint16_t SPM02_PHASE_2_POWER_FACTOR = 0x0020;
static const uint16_t SPM02_PHASE_3_POWER_FACTOR = 0x0022;

static const uint16_t SPM02_AVERAGE_L_TO_N_VOLTS = 0x0024;
static const uint16_t SPM02_AVERAGE_LINE_CURRENT = 0x0026;
static const uint16_t SPM02_UNBALANCE_LINE_CURRENT = 0x0028;
static const uint16_t SPM02_TOTAL_LINE_CURRENT = 0x002A;

static const uint16_t SPM02_TOTAL_ACTIVE_POWER = 0x002C;
static const uint16_t SPM02_TOTAL_REACTIVE_POWER = 0x002E;
static const uint16_t SPM02_TOTAL_APPARENT_POWER = 0x0030;
static const uint16_t SPM02_TOTAL_POWER_FACTOR = 0x0032;

static const uint16_t SPM02_FREQUENCY = 0x0034;

static const uint16_t SPM02_IMPORT_ACTIVE_ENERGY = 0x0036;
static const uint16_t SPM02_EXPORT_ACTIVE_ENERGY = 0x0038;
static const uint16_t SPM02_TOTAL_ACTIVE_ENERGY = 0x003A;

}  // namespace SPM02_meter
}  // namespace esphome
