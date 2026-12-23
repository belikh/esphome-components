#pragma once

#include <cstdint>
#include <string>

#include "esphome/core/component.h"

namespace esphome {
namespace openmac_csi {

class OpenMacCsi : public Component {
 public:
  void set_target(const std::string &ip, uint16_t port) {
    this->target_ip_ = ip;
    this->port_ = port;
  }
  void set_sweep(uint8_t mode) { this->sweep_mode_ = mode; }
  void set_filter(uint8_t mode) { this->filter_mode_ = mode; }
  void set_loop_ccw(bool ccw) { this->loop_ccw_ = ccw; }
  void set_rate_limit(uint32_t peer_ms, uint32_t global_ms) {
    this->peer_min_ms_ = peer_ms;
    this->global_min_ms_ = global_ms;
  }
  void set_beacon_ms(uint32_t interval_ms) { this->beacon_ms_ = interval_ms; }
  void set_gain_lock(bool enable, int gain_idx) {
    this->gain_lock_enabled_ = enable;
    this->gain_lock_idx_ = gain_idx;
  }

  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

 protected:
  std::string target_ip_;
  uint16_t port_{9100};
  uint8_t sweep_mode_{0};
  uint8_t filter_mode_{0};
  bool loop_ccw_{false};
  uint32_t peer_min_ms_{40};
  uint32_t global_min_ms_{15};
  uint32_t beacon_ms_{0};
  bool gain_lock_enabled_{false};
  int gain_lock_idx_{0};
};

}  // namespace openmac_csi
}  // namespace esphome
