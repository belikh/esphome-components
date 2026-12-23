#pragma once

#include <cstdint>

#include "esphome/core/component.h"

namespace esphome {
namespace openmac_lte {

class OpenMacLte : public Component {
 public:
  void set_mode(uint8_t mode) { this->mode_ = mode; }
  void set_freq_mhz(uint32_t freq_mhz) { this->freq_mhz_ = freq_mhz; }
  void set_window_ms(uint32_t window_ms) { this->window_ms_ = window_ms; }

  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  void exec(int argc, const char *const *argv);
  void print_status();
  void decode_mib(uint32_t freq_mhz, uint32_t window_ms);
  void decode_sib(uint32_t freq_mhz, uint32_t window_ms);
  void run_loopback();

 protected:
  uint8_t mode_{0};
  uint32_t freq_mhz_{2160};
  uint32_t window_ms_{30};
};

}  // namespace openmac_lte
}  // namespace esphome
