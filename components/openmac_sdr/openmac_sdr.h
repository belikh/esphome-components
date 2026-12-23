#pragma once

#include <cstdint>

#include "esphome/core/component.h"

namespace esphome {
namespace openmac_sdr {

// Strictly RX-only wrapper over the existing esp32-open-mac openmac-sdr C FFI.
class OpenMacSdr : public Component {
 public:
  void set_freq_mhz(uint32_t freq_mhz) { this->freq_mhz_ = freq_mhz; }
  void set_bw_mhz(uint32_t bw_mhz) { this->bw_mhz_ = bw_mhz; }
  void set_gain(bool auto_gain, uint8_t idx) {
    this->auto_gain_ = auto_gain;
    this->gain_idx_ = idx;
  }
  void set_fofs_khz(int32_t fofs_khz) { this->fofs_khz_ = fofs_khz; }
  void set_apply_ctdo(bool apply) { this->apply_ctdo_ = apply; }

  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

  bool tune_mhz(uint32_t freq_mhz);
  bool set_bandwidth_mhz(uint32_t bw_mhz);
  bool scan_lte(uint32_t freq_mhz, uint32_t bursts);

 protected:
  uint32_t freq_mhz_{2412};
  uint32_t bw_mhz_{20};
  bool auto_gain_{true};
  uint8_t gain_idx_{40};
  int32_t fofs_khz_{0};
  bool apply_ctdo_{false};
};

}  // namespace openmac_sdr
}  // namespace esphome
