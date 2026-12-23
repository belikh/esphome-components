#include "openmac_counting.h"

#include "esphome/core/hal.h"
#include "esphome/core/log.h"

extern "C" {

struct OpenmacCountingSnapshot {
  uint32_t epoch;
  uint32_t window_s;
  uint32_t wifi_unique;
  uint32_t ble_unique;
  uint32_t total_unique;
  uint32_t dwell_mean_s;
  uint32_t dwell_median_s;
  uint32_t multicast_dropped;
  uint32_t randomised_coalesced;
};

void openmac_counting_observe_wifi(const uint8_t *mac, int8_t rssi_dbm, uint8_t channel, uint64_t ts_ms);
void openmac_counting_observe_ble(const uint8_t *mac, bool ble_addr_random, int8_t rssi_dbm, uint8_t channel,
                                  uint64_t ts_ms);
void openmac_esphome_hooks_init(void);
void openmac_counting_get_snapshot(uint64_t ts_ms, OpenmacCountingSnapshot *out);

}  // extern "C"

namespace esphome {
namespace openmac_counting {

static const char *const TAG = "openmac_counting";

void OpenMacCounting::setup() { openmac_esphome_hooks_init(); }

void OpenMacCounting::observe_wifi(const uint8_t mac[6], int8_t rssi_dbm, uint8_t channel) {
  openmac_counting_observe_wifi(mac, rssi_dbm, channel, static_cast<uint64_t>(millis()));
}

void OpenMacCounting::observe_ble(const uint8_t mac[6], bool addr_random, int8_t rssi_dbm, uint8_t channel) {
  openmac_counting_observe_ble(mac, addr_random, rssi_dbm, channel, static_cast<uint64_t>(millis()));
}

void OpenMacCounting::update() {
  OpenmacCountingSnapshot snap{};
  openmac_counting_get_snapshot(static_cast<uint64_t>(millis()), &snap);

  if (this->wifi_sensor_ != nullptr) {
    this->wifi_sensor_->publish_state(static_cast<float>(snap.wifi_unique));
  }
  if (this->ble_sensor_ != nullptr) {
    this->ble_sensor_->publish_state(static_cast<float>(snap.ble_unique));
  }
  if (this->total_sensor_ != nullptr) {
    this->total_sensor_->publish_state(static_cast<float>(snap.total_unique));
  }
  if (this->dwell_sensor_ != nullptr) {
    this->dwell_sensor_->publish_state(static_cast<float>(snap.dwell_mean_s));
  }
}

void OpenMacCounting::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac privacy-safe people counter (SipHash-2-4):");
  LOG_SENSOR("  ", "Wi-Fi unique", this->wifi_sensor_);
  LOG_SENSOR("  ", "BLE unique", this->ble_sensor_);
  LOG_SENSOR("  ", "Total unique", this->total_sensor_);
  LOG_SENSOR("  ", "Mean dwell", this->dwell_sensor_);
}

}  // namespace openmac_counting
}  // namespace esphome
