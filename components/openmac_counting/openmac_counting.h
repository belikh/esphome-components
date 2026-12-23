#pragma once

#include <cstdint>

#include "esphome/components/sensor/sensor.h"
#include "esphome/core/component.h"

namespace esphome {
namespace openmac_counting {

class OpenMacCounting : public PollingComponent {
 public:
  void set_wifi_sensor(sensor::Sensor *s) { this->wifi_sensor_ = s; }
  void set_ble_sensor(sensor::Sensor *s) { this->ble_sensor_ = s; }
  void set_total_sensor(sensor::Sensor *s) { this->total_sensor_ = s; }
  void set_dwell_sensor(sensor::Sensor *s) { this->dwell_sensor_ = s; }

  void setup() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  void observe_wifi(const uint8_t mac[6], int8_t rssi_dbm, uint8_t channel);
  void observe_ble(const uint8_t mac[6], bool addr_random, int8_t rssi_dbm, uint8_t channel);

 protected:
  sensor::Sensor *wifi_sensor_{nullptr};
  sensor::Sensor *ble_sensor_{nullptr};
  sensor::Sensor *total_sensor_{nullptr};
  sensor::Sensor *dwell_sensor_{nullptr};
};

}  // namespace openmac_counting
}  // namespace esphome
