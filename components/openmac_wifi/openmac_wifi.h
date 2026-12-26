#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/core/automation.h"
#include "esphome/core/component.h"

namespace esphome {
namespace openmac_wifi {

class OpenMacWiFi : public Component {
 public:
  void set_mode(uint8_t mode) { this->mode_ = mode; }
  void set_channel(uint8_t channel) { this->channel_ = channel; }
  void set_mesh_config(const std::string &mesh_id, const std::string &passphrase, bool is_root) {
    this->mesh_id_ = mesh_id;
    this->mesh_passphrase_ = passphrase;
    this->mesh_is_root_ = is_root;
  }
  void set_standalone_init(bool standalone) { this->standalone_init_ = standalone; }
  void set_mesh_connected_sensor(binary_sensor::BinarySensor *sens) { this->mesh_connected_sensor_ = sens; }

  void add_on_mesh_connected_callback(std::function<void()> &&cb) {
    this->mesh_connected_callbacks_.add(std::move(cb));
  }
  void add_on_mesh_disconnected_callback(std::function<void()> &&cb) {
    this->mesh_disconnected_callbacks_.add(std::move(cb));
  }
  bool is_mesh_connected() const { return this->last_mesh_connected_; }

  void setup() override;
  void loop() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::WIFI + 1.0f; }

 protected:
  uint8_t mode_{1};
  uint8_t channel_{1};
  std::string mesh_id_{"openmac-mesh"};
  std::string mesh_passphrase_;
  bool mesh_is_root_{false};
  bool standalone_init_{false};
  bool last_mesh_connected_{false};
  bool state_published_{false};
  binary_sensor::BinarySensor *mesh_connected_sensor_{nullptr};
  CallbackManager<void()> mesh_connected_callbacks_;
  CallbackManager<void()> mesh_disconnected_callbacks_;
};

class MeshConnectedTrigger : public Trigger<> {
 public:
  explicit MeshConnectedTrigger(OpenMacWiFi *parent) {
    parent->add_on_mesh_connected_callback([this]() { this->trigger(); });
  }
};

class MeshDisconnectedTrigger : public Trigger<> {
 public:
  explicit MeshDisconnectedTrigger(OpenMacWiFi *parent) {
    parent->add_on_mesh_disconnected_callback([this]() { this->trigger(); });
  }
};

}  // namespace openmac_wifi
}  // namespace esphome
