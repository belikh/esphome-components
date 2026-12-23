#pragma once

#include <cstdint>
#include <string>

#include "esphome/core/component.h"

namespace esphome {
namespace openmac_ntn {

class OpenMacNtn : public Component {
 public:
  void set_mode(uint8_t mode) { this->mode_ = mode; }
  void set_orbit_preset(const std::string &preset) { this->orbit_preset_ = preset; }
  void set_freq_mhz(uint32_t freq_mhz) { this->freq_mhz_ = freq_mhz; }
  void set_window_ms(uint32_t window_ms) { this->window_ms_ = window_ms; }

  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  void print_status();
  void print_bands();
  void print_orbit(const char *preset, uint32_t freq_mhz);
  void scan_n256(uint32_t freq_mhz, uint32_t window_ms);

 protected:
  uint8_t mode_{0};
  std::string orbit_preset_{"leo"};
  uint32_t freq_mhz_{2180};
  uint32_t window_ms_{30};
};

}  // namespace openmac_ntn
}  // namespace esphome
