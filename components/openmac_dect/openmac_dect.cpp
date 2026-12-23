#include "openmac_dect.h"

#include "esphome/core/log.h"

extern "C" {
void openmac_dect_exec(int argc, const char *const *argv);
}  // extern "C"

namespace esphome {
namespace openmac_dect {

static const char *const TAG = "openmac_dect";

void OpenMacDect::print_status() {
  const char *argv[] = {"dect", "status"};
  openmac_dect_exec(2, argv);
}

void OpenMacDect::print_bands() {
  const char *argv[] = {"dect", "bands"};
  openmac_dect_exec(2, argv);
}

void OpenMacDect::setup() {
  if (this->mode_ == 1) {
    this->print_bands();
  } else {
    this->print_status();
  }
}

void OpenMacDect::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac DECT (host I/Q only; 1880-1930 MHz outside native S3 PLL):");
  ESP_LOGCONFIG(TAG, "  Mode: %u", static_cast<unsigned>(this->mode_));
}

}  // namespace openmac_dect
}  // namespace esphome
