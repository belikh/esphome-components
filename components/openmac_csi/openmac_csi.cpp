#include "openmac_csi.h"

#include "esp_err.h"
#include "esphome/core/log.h"

extern "C" {
#include "aquila_stream.h"
}

namespace esphome {
namespace openmac_csi {

static const char *const TAG = "openmac_csi";

void OpenMacCsi::setup() {
  aquila_stream_set_rate_limit(this->peer_min_ms_, this->global_min_ms_);
  aquila_stream_set_filter(static_cast<aquila_filter_mode_t>(this->filter_mode_));
  aquila_stream_set_loop_ccw(this->loop_ccw_);

  if (this->gain_lock_enabled_) {
    esp_err_t g_err = aquila_stream_set_gain_lock(true, this->gain_lock_idx_);
    if (g_err != ESP_OK) {
      ESP_LOGW(TAG, "aquila_stream_set_gain_lock failed: %s", esp_err_to_name(g_err));
    }
  }

  const char *ip_arg = this->target_ip_.empty() ? nullptr : this->target_ip_.c_str();
  esp_err_t err = aquila_stream_start(ip_arg, this->port_);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "aquila_stream_start failed: %s", esp_err_to_name(err));
    this->mark_failed();
    return;
  }

  if (this->sweep_mode_ != AQUILA_SWEEP_OFF) {
    esp_err_t s_err = aquila_stream_set_sweep(static_cast<aquila_sweep_mode_t>(this->sweep_mode_));
    if (s_err != ESP_OK) {
      ESP_LOGW(TAG, "aquila_stream_set_sweep failed: %s", esp_err_to_name(s_err));
    }
  }

  if (this->beacon_ms_ > 0) {
    aquila_stream_set_beacon_ms(this->beacon_ms_);
  }
}

void OpenMacCsi::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac CSI (AQCI v1.1):");
  ESP_LOGCONFIG(TAG, "  UDP Target: %s:%u",
                this->target_ip_.empty() ? "(serial-only)" : this->target_ip_.c_str(),
                static_cast<unsigned>(this->port_));
  ESP_LOGCONFIG(TAG, "  Sweep: %u, Filter: %u, Loop CCW: %s", static_cast<unsigned>(this->sweep_mode_),
                static_cast<unsigned>(this->filter_mode_), this->loop_ccw_ ? "YES" : "NO");
  ESP_LOGCONFIG(TAG, "  Rate limit: peer %lu ms, global %lu ms",
                static_cast<unsigned long>(this->peer_min_ms_),
                static_cast<unsigned long>(this->global_min_ms_));
  if (this->gain_lock_enabled_) {
    ESP_LOGCONFIG(TAG, "  RX Gain Lock: %d", this->gain_lock_idx_);
  }
}

}  // namespace openmac_csi
}  // namespace esphome
