#pragma once

#include <cstdint>
#include <string>

#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/core/component.h"

namespace esphome {
namespace openmac_ble {

enum BleMode : uint8_t {
  BLE_MODE_OFF = 0,
  BLE_MODE_ADV = 1,
  BLE_MODE_GATT = 2,
  BLE_MODE_SCAN = 3,
};

class OpenMacBle : public PollingComponent {
 public:
  void set_mode(uint8_t mode) { this->mode_ = mode; }
  void set_device_name(const std::string &name) { this->device_name_ = name; }
  void set_tx_power_index(uint8_t idx) { this->tx_power_idx_ = idx; }

  void set_connected_sensor(binary_sensor::BinarySensor *s) { this->connected_sensor_ = s; }
  void set_scan_devices_sensor(sensor::Sensor *s) { this->scan_devices_sensor_ = s; }
  void set_scan_packets_sensor(sensor::Sensor *s) { this->scan_packets_sensor_ = s; }
  void set_adv_events_sensor(sensor::Sensor *s) { this->adv_events_sensor_ = s; }

  void setup() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  void start_gatt();
  void stop_gatt();
  void start_adv();
  void stop_adv();
  void start_scan();
  void stop_scan();
  bool notify_text(const char *text);

 protected:
  uint8_t mode_{BLE_MODE_GATT};
  std::string device_name_{"OpenMAC-BLE"};
  uint8_t tx_power_idx_{0};

  binary_sensor::BinarySensor *connected_sensor_{nullptr};
  sensor::Sensor *scan_devices_sensor_{nullptr};
  sensor::Sensor *scan_packets_sensor_{nullptr};
  sensor::Sensor *adv_events_sensor_{nullptr};
};

}  // namespace openmac_ble
}  // namespace esphome
