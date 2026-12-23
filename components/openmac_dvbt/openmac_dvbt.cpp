#include "openmac_dvbt.h"

#include "esphome/core/log.h"

extern "C" {
void openmac_dvbt_exec(int argc, const char *const *argv);
}  // extern "C"

namespace esphome {
namespace openmac_dvbt {

static const char *const TAG = "openmac_dvbt";

void OpenMacDvbt::print_status() {
  const char *argv[] = {"dvbt", "status"};
  openmac_dvbt_exec(2, argv);
}

void OpenMacDvbt::print_bands() {
  const char *argv[] = {"dvbt", "bands"};
  openmac_dvbt_exec(2, argv);
}

void OpenMacDvbt::setup() {
  if (this->mode_ == 1) {
    this->print_bands();
  } else {
    this->print_status();
  }
}

void OpenMacDvbt::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac DVB-T (host I/Q only; VHF/UHF outside native S3 PLL):");
  ESP_LOGCONFIG(TAG, "  Mode: %u", static_cast<unsigned>(this->mode_));
}

}  // namespace openmac_dvbt
}  // namespace esphome
