#include "openmac_lte.h"

#include <cstdio>

#include "esphome/core/log.h"

extern "C" {
void openmac_lte_exec(int argc, const char *const *argv);
}  // extern "C"

namespace esphome {
namespace openmac_lte {

static const char *const TAG = "openmac_lte";

void OpenMacLte::exec(int argc, const char *const *argv) { openmac_lte_exec(argc, argv); }

void OpenMacLte::print_status() {
  const char *argv[] = {"lte", "status"};
  this->exec(2, argv);
}

void OpenMacLte::decode_mib(uint32_t freq_mhz, uint32_t window_ms) {
  char freq_buf[16];
  char win_buf[16];
  std::snprintf(freq_buf, sizeof(freq_buf), "%lu", static_cast<unsigned long>(freq_mhz));
  std::snprintf(win_buf, sizeof(win_buf), "%lu", static_cast<unsigned long>(window_ms));
  const char *argv[] = {"lte", "mib", freq_buf, win_buf};
  this->exec(4, argv);
}

void OpenMacLte::decode_sib(uint32_t freq_mhz, uint32_t window_ms) {
  char freq_buf[16];
  char win_buf[16];
  std::snprintf(freq_buf, sizeof(freq_buf), "%lu", static_cast<unsigned long>(freq_mhz));
  std::snprintf(win_buf, sizeof(win_buf), "%lu", static_cast<unsigned long>(window_ms));
  const char *argv[] = {"lte", "sib", freq_buf, win_buf};
  this->exec(4, argv);
}

void OpenMacLte::run_loopback() {
  const char *argv[] = {"lte", "loopback"};
  this->exec(2, argv);
}

void OpenMacLte::setup() {
  switch (this->mode_) {
    case 1: {
      const char *argv[] = {"lte", "bands"};
      this->exec(2, argv);
      break;
    }
    case 2:
      this->decode_mib(this->freq_mhz_, this->window_ms_);
      break;
    case 3:
      this->decode_sib(this->freq_mhz_, this->window_ms_);
      break;
    case 4:
      this->run_loopback();
      break;
    default:
      this->print_status();
      break;
  }
}

void OpenMacLte::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac LTE:");
  ESP_LOGCONFIG(TAG, "  Mode: %u, Freq: %lu MHz, Window: %lu ms", static_cast<unsigned>(this->mode_),
                static_cast<unsigned long>(this->freq_mhz_),
                static_cast<unsigned long>(this->window_ms_));
}

}  // namespace openmac_lte
}  // namespace esphome
