#pragma once

#include <cstdint>
#include <string>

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

  void setup() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::WIFI + 1.0f; }

 protected:
  uint8_t mode_{1};
  uint8_t channel_{1};
  std::string mesh_id_{"openmac-mesh"};
  std::string mesh_passphrase_;
  bool mesh_is_root_{false};
  bool standalone_init_{false};
};

}  // namespace openmac_wifi
}  // namespace esphome
