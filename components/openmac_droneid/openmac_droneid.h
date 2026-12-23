#pragma once

#include <cstddef>
#include <cstdint>

#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/core/component.h"

namespace esphome {
namespace openmac_droneid {

class OpenMacDroneId : public PollingComponent {
 public:
  void set_detected_sensor(binary_sensor::BinarySensor *s) { this->detected_sensor_ = s; }
  void set_packets_sensor(sensor::Sensor *s) { this->packets_sensor_ = s; }
  void set_latitude_sensor(sensor::Sensor *s) { this->latitude_sensor_ = s; }
  void set_longitude_sensor(sensor::Sensor *s) { this->longitude_sensor_ = s; }
  void set_altitude_sensor(sensor::Sensor *s) { this->altitude_sensor_ = s; }

  void setup() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  bool feed_ble_ad(const uint8_t *data, size_t len);
  bool feed_wifi_ie(const uint8_t *data, size_t len);

 protected:
  binary_sensor::BinarySensor *detected_sensor_{nullptr};
  sensor::Sensor *packets_sensor_{nullptr};
  sensor::Sensor *latitude_sensor_{nullptr};
  sensor::Sensor *longitude_sensor_{nullptr};
  sensor::Sensor *altitude_sensor_{nullptr};
};

}  // namespace openmac_droneid
}  // namespace esphome
