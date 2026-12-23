#include "openmac_sdr.h"

#include "esphome/core/log.h"

extern "C" {
int openmac_sdr_set_freq(uint32_t freq_mhz);
int openmac_sdr_set_bw(uint32_t bw_mhz);
int openmac_sdr_set_gain(bool auto_gain, uint8_t idx);
void openmac_sdr_set_fofs(int32_t fofs_khz);
int openmac_sdr_ctdo_apply(void);
int openmac_sdr_lte_scan(uint32_t freq_mhz, uint32_t bursts_arg);
}  // extern "C"

namespace esphome {
namespace openmac_sdr {

static const char *const TAG = "openmac_sdr";

void OpenMacSdr::setup() {
  if (this->apply_ctdo_) {
    int ctdo_rc = openmac_sdr_ctdo_apply();
    if (ctdo_rc != 0) {
      ESP_LOGW(TAG, "openmac_sdr_ctdo_apply failed (rc=%d)", ctdo_rc);
    }
  }

  openmac_sdr_set_fofs(this->fofs_khz_);

  int g_rc = openmac_sdr_set_gain(this->auto_gain_, this->gain_idx_);
  if (g_rc != 0) {
    ESP_LOGW(TAG, "openmac_sdr_set_gain failed (rc=%d)", g_rc);
  }

  if (!this->set_bandwidth_mhz(this->bw_mhz_)) {
    ESP_LOGW(TAG, "openmac_sdr_set_bw(%lu) failed", static_cast<unsigned long>(this->bw_mhz_));
  }

  if (!this->tune_mhz(this->freq_mhz_)) {
    ESP_LOGE(TAG, "openmac_sdr_set_freq(%lu) failed", static_cast<unsigned long>(this->freq_mhz_));
    this->mark_failed();
  }
}

void OpenMacSdr::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac SDR (RX-only):");
  ESP_LOGCONFIG(TAG, "  Centre frequency: %lu MHz, BW: %lu MHz",
                static_cast<unsigned long>(this->freq_mhz_),
                static_cast<unsigned long>(this->bw_mhz_));
  ESP_LOGCONFIG(TAG, "  Gain: %s (idx %u), FOFS: %ld kHz, CTDO apply: %s",
                this->auto_gain_ ? "auto" : "locked", static_cast<unsigned>(this->gain_idx_),
                static_cast<long>(this->fofs_khz_), this->apply_ctdo_ ? "YES" : "NO");
}

bool OpenMacSdr::tune_mhz(uint32_t freq_mhz) {
  if (openmac_sdr_set_freq(freq_mhz) == 0) {
    this->freq_mhz_ = freq_mhz;
    return true;
  }
  return false;
}

bool OpenMacSdr::set_bandwidth_mhz(uint32_t bw_mhz) {
  if (openmac_sdr_set_bw(bw_mhz) == 0) {
    this->bw_mhz_ = bw_mhz;
    return true;
  }
  return false;
}

bool OpenMacSdr::scan_lte(uint32_t freq_mhz, uint32_t bursts) {
  return openmac_sdr_lte_scan(freq_mhz, bursts) == 0;
}

}  // namespace openmac_sdr
}  // namespace esphome
