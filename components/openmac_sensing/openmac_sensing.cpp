#include "openmac_sensing.h"

#include "esphome/core/log.h"

extern "C" {

struct OpenmacSensingStatus {
  uint32_t frames;
  uint8_t presence_state;
  bool motion;
  int8_t rssi_dbm;
  uint16_t confidence_permille;
  uint32_t distance_cm;
};

int openmac_sensing_feed_aqci(const uint8_t *data, size_t len);
void openmac_esphome_hooks_init(void);
void openmac_sensing_get_status(OpenmacSensingStatus *out);

}  // extern "C"

namespace esphome {
namespace openmac_sensing {

static const char *const TAG = "openmac_sensing";

void OpenMacSensing::setup() { openmac_esphome_hooks_init(); }

bool OpenMacSensing::feed_aqci(const uint8_t *data, size_t len) {
  return openmac_sensing_feed_aqci(data, len) != 0;
}

void OpenMacSensing::update() {
  OpenmacSensingStatus st{};
  openmac_sensing_get_status(&st);

  if (this->presence_sensor_ != nullptr) {
    this->presence_sensor_->publish_state(st.presence_state != 0);
  }
  if (this->motion_sensor_ != nullptr) {
    this->motion_sensor_->publish_state(st.motion);
  }
  if (this->confidence_sensor_ != nullptr) {
    this->confidence_sensor_->publish_state(static_cast<float>(st.confidence_permille) * 0.1f);
  }
  if (this->distance_sensor_ != nullptr && st.distance_cm > 0) {
    this->distance_sensor_->publish_state(static_cast<float>(st.distance_cm) * 0.01f);
  }
}

void OpenMacSensing::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac CSI sensing (AQCI v1.1):");
  LOG_BINARY_SENSOR("  ", "Presence", this->presence_sensor_);
  LOG_BINARY_SENSOR("  ", "Motion", this->motion_sensor_);
  LOG_SENSOR("  ", "Confidence", this->confidence_sensor_);
  LOG_SENSOR("  ", "Distance", this->distance_sensor_);
}

}  // namespace openmac_sensing
}  // namespace esphome
