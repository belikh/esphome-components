#pragma once

#include <cstdint>

#include "esphome/core/component.h"

namespace esphome {
namespace openmac_ism24 {

class OpenMacIsm24 : public Component {
 public:
  void set_mode(uint8_t mode) { this->mode_ = mode; }
  void set_freq_mhz(uint32_t freq_mhz) { this->freq_mhz_ = freq_mhz; }
  void set_rate_mbps(uint8_t rate) { this->rate_mbps_ = rate; }
  void set_ant_channel(uint8_t ch) { this->ant_channel_ = ch; }
  void set_window_ms(uint32_t window_ms) { this->window_ms_ = window_ms; }

  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  void print_status();
  void scan_esb(uint32_t freq_mhz, uint8_t rate_mbps, uint32_t window_ms);
  void scan_ant(uint8_t channel, uint32_t window_ms);

 protected:
  uint8_t mode_{0};
  uint32_t freq_mhz_{2402};
  uint8_t rate_mbps_{2};
  uint8_t ant_channel_{57};
  uint32_t window_ms_{20};
};

}  // namespace openmac_ism24
}  // namespace esphome
