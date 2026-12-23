"""ESPHome external component for the pure-Rust esp32-open-mac BLE 5.0 stack."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import binary_sensor, esp32, sensor
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_NAME, CONF_MODE, ENTITY_CATEGORY_DIAGNOSTIC

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi"]
AUTO_LOAD = ["binary_sensor", "sensor"]

CONF_TX_POWER_INDEX = "tx_power_index"
CONF_CONNECTED = "connected"
CONF_SCAN_DEVICES = "scan_devices"
CONF_ADV_EVENTS = "adv_events"
CONF_SCAN_PACKETS = "scan_packets"

MODES = {
    "OFF": 0,
    "ADV": 1,
    "GATT": 2,
    "SCAN": 3,
}

openmac_ble_ns = cg.esphome_ns.namespace("openmac_ble")
OpenMacBle = openmac_ble_ns.class_("OpenMacBle", cg.PollingComponent)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacBle),
            cv.Optional(CONF_MODE, default="GATT"): cv.one_of(
                *MODES.keys(), upper=True
            ),
            cv.Optional(CONF_NAME, default="OpenMAC-BLE"): cv.string_strict,
            cv.Optional(CONF_TX_POWER_INDEX, default=0): cv.int_range(min=0, max=15),
            cv.Optional(CONF_CONNECTED): binary_sensor.binary_sensor_schema(
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
            cv.Optional(CONF_SCAN_DEVICES): sensor.sensor_schema(
                accuracy_decimals=0,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
            cv.Optional(CONF_SCAN_PACKETS): sensor.sensor_schema(
                accuracy_decimals=0,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
            cv.Optional(CONF_ADV_EVENTS): sensor.sensor_schema(
                accuracy_decimals=0,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
        }
    ).extend(cv.polling_component_schema("5s")),
    cv.only_on_esp32,
    cv.only_with_framework("esp-idf"),
    esp32.only_on_variant(supported=[esp32.const.VARIANT_ESP32S3]),
)


async def to_code(config: dict) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_mode(MODES[config[CONF_MODE]]))
    cg.add(var.set_device_name(config[CONF_NAME]))
    cg.add(var.set_tx_power_index(config[CONF_TX_POWER_INDEX]))

    if CONF_CONNECTED in config:
        sens = await binary_sensor.new_binary_sensor(config[CONF_CONNECTED])
        cg.add(var.set_connected_sensor(sens))
    if CONF_SCAN_DEVICES in config:
        sens = await sensor.new_sensor(config[CONF_SCAN_DEVICES])
        cg.add(var.set_scan_devices_sensor(sens))
    if CONF_SCAN_PACKETS in config:
        sens = await sensor.new_sensor(config[CONF_SCAN_PACKETS])
        cg.add(var.set_scan_packets_sensor(sens))
    if CONF_ADV_EVENTS in config:
        sens = await sensor.new_sensor(config[CONF_ADV_EVENTS])
        cg.add(var.set_adv_events_sensor(sens))
