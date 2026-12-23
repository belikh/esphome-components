#pragma once

#include <cstddef>
#include <cstdint>

#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/core/component.h"

namespace esphome {
namespace openmac_sensing {

class OpenMacSensing : public PollingComponent {
 public:
  void set_presence_sensor(binary_sensor::BinarySensor *s) { this->presence_sensor_ = s; }
  void set_motion_sensor(binary_sensor::BinarySensor *s) { this->motion_sensor_ = s; }
  void set_confidence_sensor(sensor::Sensor *s) { this->confidence_sensor_ = s; }
  void set_distance_sensor(sensor::Sensor *s) { this->distance_sensor_ = s; }

  void setup() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  bool feed_aqci(const uint8_t *data, size_t len);

 protected:
  binary_sensor::BinarySensor *presence_sensor_{nullptr};
  binary_sensor::BinarySensor *motion_sensor_{nullptr};
  sensor::Sensor *confidence_sensor_{nullptr};
  sensor::Sensor *distance_sensor_{nullptr};
};

}  // namespace openmac_sensing
}  // namespace esphome
