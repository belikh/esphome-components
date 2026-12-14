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

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    err = esp_wifi_init(&cfg);
    if (err != ESP_OK) {
      ESP_LOGE(TAG, "esp_wifi_init failed: %s", esp_err_to_name(err));
      this->mark_failed();
      return;
    }

    if (this->mode_ == 0) {
      openmac_wifi_set_mesh_mode(this->mesh_id_.c_str(), this->mesh_passphrase_.c_str(), this->mesh_is_root_);
    } else {
      esp_wifi_set_channel(this->channel_, WIFI_SECOND_CHAN_NONE);
      esp_wifi_start();
    }
  } else if (this->mode_ == 0) {
    openmac_wifi_set_mesh_mode(this->mesh_id_.c_str(), this->mesh_passphrase_.c_str(), this->mesh_is_root_);
  }
}

void OpenMacWiFi::dump_config() {
  ESP_LOGCONFIG(TAG, "esp32-open-mac Wi-Fi:");
  ESP_LOGCONFIG(TAG, "  PHY Version: %s", get_phy_version_str());
  ESP_LOGCONFIG(TAG, "  Mode: %u, Channel: %u", static_cast<unsigned>(this->mode_), static_cast<unsigned>(this->channel_));
  ESP_LOGCONFIG(TAG, "  Zero-blob build: YES");
}

}  // namespace openmac_wifi
}  // namespace esphome
