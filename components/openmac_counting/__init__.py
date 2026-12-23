"""ESPHome external component for esp32-open-mac privacy-safe Wi-Fi/BLE people counting."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import esp32, sensor
import esphome.config_validation as cv
from esphome.const import CONF_ID, ENTITY_CATEGORY_DIAGNOSTIC, UNIT_SECOND

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi"]
AUTO_LOAD = ["sensor"]

CONF_WIFI_COUNT = "wifi_count"
CONF_BLE_COUNT = "ble_count"
CONF_TOTAL_COUNT = "total_count"
CONF_DWELL_MEAN = "dwell_mean"

openmac_counting_ns = cg.esphome_ns.namespace("openmac_counting")
OpenMacCounting = openmac_counting_ns.class_("OpenMacCounting", cg.PollingComponent)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacCounting),
            cv.Optional(CONF_WIFI_COUNT): sensor.sensor_schema(accuracy_decimals=0),
            cv.Optional(CONF_BLE_COUNT): sensor.sensor_schema(accuracy_decimals=0),
            cv.Optional(CONF_TOTAL_COUNT): sensor.sensor_schema(accuracy_decimals=0),
            cv.Optional(CONF_DWELL_MEAN): sensor.sensor_schema(
                unit_of_measurement=UNIT_SECOND,
                accuracy_decimals=0,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
        }
    ).extend(cv.polling_component_schema("10s")),
    cv.only_on_esp32,
    cv.only_with_framework("esp-idf"),
    esp32.only_on_variant(supported=[esp32.const.VARIANT_ESP32S3]),
)


async def to_code(config: dict) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    if CONF_WIFI_COUNT in config:
        cg.add(var.set_wifi_sensor(await sensor.new_sensor(config[CONF_WIFI_COUNT])))
    if CONF_BLE_COUNT in config:
        cg.add(var.set_ble_sensor(await sensor.new_sensor(config[CONF_BLE_COUNT])))
    if CONF_TOTAL_COUNT in config:
        cg.add(var.set_total_sensor(await sensor.new_sensor(config[CONF_TOTAL_COUNT])))
    if CONF_DWELL_MEAN in config:
        cg.add(var.set_dwell_sensor(await sensor.new_sensor(config[CONF_DWELL_MEAN])))
