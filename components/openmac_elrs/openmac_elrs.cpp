#include "openmac_elrs.h"

#include <cstdio>

#include "esphome/core/log.h"

extern "C" {
void openmac_elrs_exec(int argc, const char *const *argv);
}  // extern "C"

namespace esphome {
namespace openmac_elrs {

static const char *const TAG = "openmac_elrs";

void OpenMacElrs::print_status() {
  const char *argv[] = {"elrs", "status"};
  openmac_elrs_exec(2, argv);
}

void OpenMacElrs::scan(uint32_t freq_mhz, uint32_t window_ms) {
  char freq_buf[16];
  char win_buf[16];
  std::snprintf(freq_buf, sizeof(freq_buf), "%lu", static_cast<unsigned long>(freq_mhz));
  std::snprintf(win_buf, sizeof(win_buf), "%lu", static_cast<unsigned long>(window_ms));
  const char *argv[] = {"elrs", "scan", freq_buf, win_buf};
  openmac_elrs_exec(4, argv);
}

void OpenMacElrs::setup() {
  if (this->scan_on_boot_) {
    this->scan(this->freq_mhz_, this->window_ms_);
  } else {
    this->print_status();
  }
}

void OpenMacElrs::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac ELRS (2.4 GHz RX):");
  ESP_LOGCONFIG(TAG, "  Freq: %lu MHz, Window: %lu ms, Scan on boot: %s",
                static_cast<unsigned long>(this->freq_mhz_),
                static_cast<unsigned long>(this->window_ms_),
                this->scan_on_boot_ ? "YES" : "NO");
}

}  // namespace openmac_elrs
}  // namespace esphome
