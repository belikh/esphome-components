#include "openmac_ism24.h"

#include <cstdio>

#include "esphome/core/log.h"

extern "C" {
void openmac_ism_exec(int argc, const char *const *argv);
}  // extern "C"

namespace esphome {
namespace openmac_ism24 {

static const char *const TAG = "openmac_ism24";

void OpenMacIsm24::print_status() {
  const char *argv[] = {"ism", "status"};
  openmac_ism_exec(2, argv);
}

void OpenMacIsm24::scan_esb(uint32_t freq_mhz, uint8_t rate_mbps, uint32_t window_ms) {
  char freq_buf[16];
  char rate_buf[8];
  char win_buf[16];
  std::snprintf(freq_buf, sizeof(freq_buf), "%lu", static_cast<unsigned long>(freq_mhz));
  std::snprintf(rate_buf, sizeof(rate_buf), "%u", static_cast<unsigned>(rate_mbps));
  std::snprintf(win_buf, sizeof(win_buf), "%lu", static_cast<unsigned long>(window_ms));
  const char *argv[] = {"ism", "esb", freq_buf, rate_buf, win_buf};
  openmac_ism_exec(5, argv);
}

void OpenMacIsm24::scan_ant(uint8_t channel, uint32_t window_ms) {
  char ch_buf[8];
  char win_buf[16];
  std::snprintf(ch_buf, sizeof(ch_buf), "%u", static_cast<unsigned>(channel));
  std::snprintf(win_buf, sizeof(win_buf), "%lu", static_cast<unsigned long>(window_ms));
  const char *argv[] = {"ism", "ant", ch_buf, win_buf};
  openmac_ism_exec(4, argv);
}

void OpenMacIsm24::setup() {
  switch (this->mode_) {
    case 1:
      this->scan_esb(this->freq_mhz_, this->rate_mbps_, this->window_ms_);
      break;
    case 2:
      this->scan_ant(this->ant_channel_, this->window_ms_);
      break;
    default:
      this->print_status();
      break;
  }
}

void OpenMacIsm24::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac ISM 2.4 GHz (ESB/ANT+):");
  ESP_LOGCONFIG(TAG, "  Mode: %u, Freq: %lu MHz, Rate: %u Mbps, ANT ch: %u",
                static_cast<unsigned>(this->mode_), static_cast<unsigned long>(this->freq_mhz_),
                static_cast<unsigned>(this->rate_mbps_), static_cast<unsigned>(this->ant_channel_));
}

}  // namespace openmac_ism24
}  // namespace esphome
