#include "openmac_droneid.h"

#include "esphome/core/log.h"

extern "C" {

struct OpenmacDroneIdStatus {
  bool seen;
  bool has_location;
  uint32_t packet_count;
  int32_t lat_e7;
  int32_t lon_e7;
  int32_t altitude_dm;
  uint32_t speed_cm_s;
};

int openmac_droneid_feed_ble_ad(const uint8_t *data, size_t len);
int openmac_droneid_feed_wifi_ie(const uint8_t *data, size_t len);
void openmac_esphome_hooks_init(void);
void openmac_droneid_get_status(OpenmacDroneIdStatus *out);

}  // extern "C"

namespace esphome {
namespace openmac_droneid {

static const char *const TAG = "openmac_droneid";

void OpenMacDroneId::setup() { openmac_esphome_hooks_init(); }

bool OpenMacDroneId::feed_ble_ad(const uint8_t *data, size_t len) {
  return openmac_droneid_feed_ble_ad(data, len) != 0;
}

bool OpenMacDroneId::feed_wifi_ie(const uint8_t *data, size_t len) {
  return openmac_droneid_feed_wifi_ie(data, len) != 0;
}

void OpenMacDroneId::update() {
  OpenmacDroneIdStatus st{};
  openmac_droneid_get_status(&st);

  if (this->detected_sensor_ != nullptr) {
    this->detected_sensor_->publish_state(st.seen);
  }
  if (this->packets_sensor_ != nullptr) {
    this->packets_sensor_->publish_state(static_cast<float>(st.packet_count));
  }
  if (st.has_location) {
    if (this->latitude_sensor_ != nullptr) {
      this->latitude_sensor_->publish_state(static_cast<float>(st.lat_e7) * 1e-7f);
    }
    if (this->longitude_sensor_ != nullptr) {
      this->longitude_sensor_->publish_state(static_cast<float>(st.lon_e7) * 1e-7f);
    }
    if (this->altitude_sensor_ != nullptr) {
      this->altitude_sensor_->publish_state(static_cast<float>(st.altitude_dm) * 0.1f);
    }
  }
}

void OpenMacDroneId::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac OpenDroneID (ASTM F3411-22a):");
  LOG_BINARY_SENSOR("  ", "Detected", this->detected_sensor_);
  LOG_SENSOR("  ", "Packets", this->packets_sensor_);
  LOG_SENSOR("  ", "Latitude", this->latitude_sensor_);
  LOG_SENSOR("  ", "Longitude", this->longitude_sensor_);
  LOG_SENSOR("  ", "Altitude", this->altitude_sensor_);
}

}  // namespace openmac_droneid
}  // namespace esphome
