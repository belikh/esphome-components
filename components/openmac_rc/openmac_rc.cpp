#include "openmac_rc.h"

#include <cstdio>

#include "esphome/core/log.h"

extern "C" {
void openmac_rc_exec(int argc, const char *const *argv);
}  // extern "C"

namespace esphome {
namespace openmac_rc {

static const char *const TAG = "openmac_rc";

void OpenMacRc::print_status() {
  const char *argv[] = {"rc", "status"};
  openmac_rc_exec(2, argv);
}

void OpenMacRc::scan(uint32_t freq_mhz, uint32_t window_ms) {
  char freq_buf[16];
  char win_buf[16];
  std::snprintf(freq_buf, sizeof(freq_buf), "%lu", static_cast<unsigned long>(freq_mhz));
  std::snprintf(win_buf, sizeof(win_buf), "%lu", static_cast<unsigned long>(window_ms));
  const char *argv[] = {"rc", "scan", freq_buf, win_buf};
  openmac_rc_exec(4, argv);
}

void OpenMacRc::setup() {
  if (this->scan_on_boot_) {
    this->scan(this->freq_mhz_, this->window_ms_);
  } else {
    this->print_status();
  }
}

void OpenMacRc::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac RC (DSMX/FASST/AFHDS-2A/ACCST D16):");
  ESP_LOGCONFIG(TAG, "  Freq: %lu MHz, Window: %lu ms, Scan on boot: %s",
                static_cast<unsigned long>(this->freq_mhz_),
                static_cast<unsigned long>(this->window_ms_),
                this->scan_on_boot_ ? "YES" : "NO");
}

}  // namespace openmac_rc
}  // namespace esphome
