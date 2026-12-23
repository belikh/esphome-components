#include "openmac_ble.h"

#include "esphome/core/log.h"

extern "C" {

// Matches rust/openmac-ble/src/hw.rs::OpenmacBleStatus (#[repr(C)]).
struct OpenmacBleStatus {
  bool inited;
  bool adv_active;
  bool scan_active;
  uint32_t rwble_version;
  uint32_t tx_irq;
  uint32_t rx_irq;
  uint32_t end_irq;
  uint32_t skip_irq;
  uint32_t err_irq;
  uint32_t last_err_stat;
  uint32_t last_fsm_err;
  uint32_t adv_events;
  uint32_t scan_pkts;
  uint32_t scan_devs;
  uint8_t bd_addr[6];
  bool connectable;
  bool connected;
  uint32_t conn_count;
  uint32_t conn_events;
  uint32_t conn_rx_pkts;
  uint32_t conn_tx_pkts;
  uint32_t gatt_rx;
  uint32_t gatt_tx;
  uint32_t conn_tx_drops;
};

int32_t openmac_ble_init(void);
int32_t openmac_ble_adv_start(const char *name);
void openmac_ble_adv_stop(void);
int32_t openmac_ble_gatt_start(const char *name);
void openmac_ble_gatt_stop(void);
int32_t openmac_ble_gatt_notify(const char *text);
uint8_t openmac_ble_set_tx_power(uint8_t level_idx);
int32_t openmac_ble_scan_start(void);
void openmac_ble_scan_stop(void);
void openmac_ble_get_status(OpenmacBleStatus *out);

}  // extern "C"

namespace esphome {
namespace openmac_ble {

static const char *const TAG = "openmac_ble";

void OpenMacBle::setup() {
  int32_t rc = openmac_ble_init();
  if (rc != 0) {
    ESP_LOGE(TAG, "openmac_ble_init failed (rc=%ld)", static_cast<long>(rc));
    this->mark_failed();
    return;
  }

  openmac_ble_set_tx_power(this->tx_power_idx_);

  switch (this->mode_) {
    case BLE_MODE_ADV:
      this->start_adv();
      break;
    case BLE_MODE_GATT:
      this->start_gatt();
      break;
    case BLE_MODE_SCAN:
      this->start_scan();
      break;
    default:
      break;
  }
}

void OpenMacBle::update() {
  OpenmacBleStatus st{};
  openmac_ble_get_status(&st);

  if (this->connected_sensor_ != nullptr) {
    this->connected_sensor_->publish_state(st.connected);
  }
  if (this->scan_devices_sensor_ != nullptr) {
    this->scan_devices_sensor_->publish_state(static_cast<float>(st.scan_devs));
  }
  if (this->scan_packets_sensor_ != nullptr) {
    this->scan_packets_sensor_->publish_state(static_cast<float>(st.scan_pkts));
  }
  if (this->adv_events_sensor_ != nullptr) {
    this->adv_events_sensor_->publish_state(static_cast<float>(st.adv_events));
  }
}

void OpenMacBle::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac BLE 5.0:");
  ESP_LOGCONFIG(TAG, "  Mode: %u, Name: %s, TX power idx: %u", static_cast<unsigned>(this->mode_),
                this->device_name_.c_str(), static_cast<unsigned>(this->tx_power_idx_));
}

void OpenMacBle::start_gatt() {
  int32_t rc = openmac_ble_gatt_start(this->device_name_.c_str());
  if (rc != 0) {
    ESP_LOGW(TAG, "openmac_ble_gatt_start failed (rc=%ld)", static_cast<long>(rc));
  }
}

void OpenMacBle::stop_gatt() { openmac_ble_gatt_stop(); }

void OpenMacBle::start_adv() {
  int32_t rc = openmac_ble_adv_start(this->device_name_.c_str());
  if (rc != 0) {
    ESP_LOGW(TAG, "openmac_ble_adv_start failed (rc=%ld)", static_cast<long>(rc));
  }
}

void OpenMacBle::stop_adv() { openmac_ble_adv_stop(); }

void OpenMacBle::start_scan() {
  int32_t rc = openmac_ble_scan_start();
  if (rc != 0) {
    ESP_LOGW(TAG, "openmac_ble_scan_start failed (rc=%ld)", static_cast<long>(rc));
  }
}

void OpenMacBle::stop_scan() { openmac_ble_scan_stop(); }

bool OpenMacBle::notify_text(const char *text) {
  return text != nullptr && openmac_ble_gatt_notify(text) == 0;
}

}  // namespace openmac_ble
}  // namespace esphome
