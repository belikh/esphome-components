#include "openmac_ntn.h"

#include <cstdio>

#include "esphome/core/log.h"

extern "C" {
void openmac_ntn_exec(int argc, const char *const *argv);
}  // extern "C"

namespace esphome {
namespace openmac_ntn {

static const char *const TAG = "openmac_ntn";

void OpenMacNtn::print_status() {
  const char *argv[] = {"ntn", "status"};
  openmac_ntn_exec(2, argv);
}

void OpenMacNtn::print_bands() {
  const char *argv[] = {"ntn", "bands"};
  openmac_ntn_exec(2, argv);
}

void OpenMacNtn::print_orbit(const char *preset, uint32_t freq_mhz) {
  char freq_buf[16];
  std::snprintf(freq_buf, sizeof(freq_buf), "%lu", static_cast<unsigned long>(freq_mhz));
  const char *argv[] = {"ntn", "orbit", preset, freq_buf};
  openmac_ntn_exec(4, argv);
}

void OpenMacNtn::scan_n256(uint32_t freq_mhz, uint32_t window_ms) {
  char freq_buf[16];
  char win_buf[16];
  std::snprintf(freq_buf, sizeof(freq_buf), "%lu", static_cast<unsigned long>(freq_mhz));
  std::snprintf(win_buf, sizeof(win_buf), "%lu", static_cast<unsigned long>(window_ms));
  const char *argv[] = {"ntn", "scan", freq_buf, win_buf};
  openmac_ntn_exec(4, argv);
}

void OpenMacNtn::setup() {
  switch (this->mode_) {
    case 1:
      this->print_bands();
      break;
    case 2:
      this->print_orbit(this->orbit_preset_.c_str(), this->freq_mhz_);
      break;
    case 3:
      this->scan_n256(this->freq_mhz_, this->window_ms_);
      break;
    default:
      this->print_status();
      break;
  }
}

void OpenMacNtn::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac NTN (n256 S-band DL 2170-2200 MHz):");
  ESP_LOGCONFIG(TAG, "  Mode: %u, Orbit: %s, Freq: %lu MHz, Window: %lu ms",
                static_cast<unsigned>(this->mode_), this->orbit_preset_.c_str(),
                static_cast<unsigned long>(this->freq_mhz_),
                static_cast<unsigned long>(this->window_ms_));
}

}  // namespace openmac_ntn
}  // namespace esphome
