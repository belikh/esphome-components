#include "openmac_wifi.h"

#include <cassert>

#include "esp_event.h"
#include "esp_mac.h"
#include "esp_netif.h"
#include "esp_phy_init.h"
#include "esp_wifi.h"
#include "esphome/core/log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

extern "C" {
#include "hardware.h"
}

namespace {
volatile bool s_hw_task_started = false;

bool is_zero_mac(const uint8_t mac[6]) {
  for (int i = 0; i < 6; i++) {
    if (mac[i] != 0) {
      return false;
    }
  }
  return true;
}
}  // namespace

extern "C" void openmac_ensure_hw_started(void) {
  if (s_hw_task_started) {
    return;
  }
  s_hw_task_started = true;
  if (is_zero_mac(iface_1_mac_addr)) {
    esp_read_mac(iface_1_mac_addr, ESP_MAC_WIFI_STA);
  }
  if (is_zero_mac(iface_2_mac_addr)) {
    esp_read_mac(iface_2_mac_addr, ESP_MAC_WIFI_SOFTAP);
  }
  BaseType_t ok = xTaskCreatePinnedToCore(&wifi_hardware_task, "wifi_hardware", 6144, nullptr, 23, nullptr, 0);
  assert(ok == pdPASS);
}

namespace esphome {
namespace openmac_wifi {

static const char *const TAG = "openmac_wifi";

void OpenMacWiFi::setup() {
  ESP_LOGI(TAG, "esp32-open-mac PHY version: %s", get_phy_version_str());

  if (this->standalone_init_) {
    esp_err_t err = esp_netif_init();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
      ESP_LOGE(TAG, "esp_netif_init failed: %s", esp_err_to_name(err));
      this->mark_failed();
      return;
    }
    err = esp_event_loop_create_default();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) {
      ESP_LOGE(TAG, "esp_event_loop_create_default failed: %s", esp_err_to_name(err));
      this->mark_failed();
      return;
    }

    if (esp_netif_get_handle_from_ifkey("WIFI_STA_DEF") == nullptr) {
      esp_netif_create_default_wifi_sta();
    }

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    err = esp_wifi_init(&cfg);
    if (err != ESP_OK) {
      ESP_LOGE(TAG, "esp_wifi_init failed: %s", esp_err_to_name(err));
      this->mark_failed();
      return;
    }

    esp_wifi_set_channel(this->channel_, WIFI_SECOND_CHAN_NONE);
    if (this->mode_ == 0) {
      openmac_wifi_set_mesh_mode(this->mesh_id_.c_str(), this->mesh_passphrase_.c_str(), this->mesh_is_root_);
    }
    esp_wifi_start();
  } else if (this->mode_ == 0) {
    esp_wifi_set_channel(this->channel_, WIFI_SECOND_CHAN_NONE);
    openmac_wifi_set_mesh_mode(this->mesh_id_.c_str(), this->mesh_passphrase_.c_str(), this->mesh_is_root_);
  }
}

void OpenMacWiFi::loop() {
  if (this->mode_ != 0) {
    return;
  }
  const bool now = openmac_wifi_is_mesh_connected();
  if (!this->state_published_) {
    this->state_published_ = true;
    this->last_mesh_connected_ = now;
    if (this->mesh_connected_sensor_ != nullptr) {
      this->mesh_connected_sensor_->publish_state(now);
    }
    if (now) {
      this->mesh_connected_callbacks_.call();
    }
    return;
  }
  if (now != this->last_mesh_connected_) {
    this->last_mesh_connected_ = now;
    ESP_LOGI(TAG, "802.11s mesh peer link: %s", now ? "CONNECTED" : "DISCONNECTED");
    if (this->mesh_connected_sensor_ != nullptr) {
      this->mesh_connected_sensor_->publish_state(now);
    }
    if (now) {
      this->mesh_connected_callbacks_.call();
    } else {
      this->mesh_disconnected_callbacks_.call();
    }
  }
}

void OpenMacWiFi::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac Wi-Fi:");
  ESP_LOGCONFIG(TAG, "  PHY Version: %s", get_phy_version_str());
  ESP_LOGCONFIG(TAG, "  Mode: %u, Channel: %u", static_cast<unsigned>(this->mode_), static_cast<unsigned>(this->channel_));
  if (this->mode_ == 0) {
    ESP_LOGCONFIG(TAG, "  802.11s Mesh ID: %s (Root: %s)", this->mesh_id_.c_str(), this->mesh_is_root_ ? "YES" : "NO");
  }
  ESP_LOGCONFIG(TAG, "  Zero-blob build: YES");
}

}  // namespace openmac_wifi
}  // namespace esphome
