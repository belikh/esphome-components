#pragma once

#include <cstdint>

#include "esphome/core/component.h"

namespace esphome {
namespace openmac_dect {

// Exposes DECT band metadata; native ESP32-S3 tuning below 2.0 GHz is rejected by firmware.
class OpenMacDect : public Component {
 public:
  void set_mode(uint8_t mode) { this->mode_ = mode; }

  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  void print_status();
  void print_bands();

 protected:
  uint8_t mode_{0};
};

}  // namespace openmac_dect
}  // namespace esphome
