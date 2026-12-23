#pragma once

#include <cstdint>

#include "esphome/core/component.h"

namespace esphome {
namespace openmac_elrs {

class OpenMacElrs : public Component {
 public:
  void set_freq_mhz(uint32_t freq_mhz) { this->freq_mhz_ = freq_mhz; }
  void set_window_ms(uint32_t window_ms) { this->window_ms_ = window_ms; }
  void set_scan_on_boot(bool scan) { this->scan_on_boot_ = scan; }

  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  void print_status();
  void scan(uint32_t freq_mhz, uint32_t window_ms);

 protected:
  uint32_t freq_mhz_{2440};
  uint32_t window_ms_{20};
  bool scan_on_boot_{false};
};

}  // namespace openmac_elrs
}  // namespace esphome
