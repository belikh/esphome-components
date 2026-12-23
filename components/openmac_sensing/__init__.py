"""ESPHome external component for esp32-open-mac CSI presence and motion analytics."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import binary_sensor, esp32, sensor
import esphome.config_validation as cv
from esphome.const import (
    CONF_ID,
    DEVICE_CLASS_MOTION,
    DEVICE_CLASS_OCCUPANCY,
    ENTITY_CATEGORY_DIAGNOSTIC,
    UNIT_METER,
    UNIT_PERCENT,
)

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi", "openmac_csi"]
AUTO_LOAD = ["binary_sensor", "sensor"]

CONF_PRESENCE = "presence"
CONF_MOTION = "motion"
CONF_CONFIDENCE = "confidence"
CONF_DISTANCE = "distance"

openmac_sensing_ns = cg.esphome_ns.namespace("openmac_sensing")
OpenMacSensing = openmac_sensing_ns.class_("OpenMacSensing", cg.PollingComponent)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacSensing),
            cv.Optional(CONF_PRESENCE): binary_sensor.binary_sensor_schema(
                device_class=DEVICE_CLASS_OCCUPANCY,
            ),
            cv.Optional(CONF_MOTION): binary_sensor.binary_sensor_schema(
                device_class=DEVICE_CLASS_MOTION,
            ),
            cv.Optional(CONF_CONFIDENCE): sensor.sensor_schema(
                unit_of_measurement=UNIT_PERCENT,
                accuracy_decimals=1,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
            cv.Optional(CONF_DISTANCE): sensor.sensor_schema(
                unit_of_measurement=UNIT_METER,
                accuracy_decimals=2,
            ),
        }
    ).extend(cv.polling_component_schema("2s")),
    cv.only_on_esp32,
    cv.only_with_framework("esp-idf"),
    esp32.only_on_variant(supported=[esp32.const.VARIANT_ESP32S3]),
)


async def to_code(config: dict) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    if CONF_PRESENCE in config:
        cg.add(var.set_presence_sensor(await binary_sensor.new_binary_sensor(config[CONF_PRESENCE])))
    if CONF_MOTION in config:
        cg.add(var.set_motion_sensor(await binary_sensor.new_binary_sensor(config[CONF_MOTION])))
    if CONF_CONFIDENCE in config:
        cg.add(var.set_confidence_sensor(await sensor.new_sensor(config[CONF_CONFIDENCE])))
    if CONF_DISTANCE in config:
        cg.add(var.set_distance_sensor(await sensor.new_sensor(config[CONF_DISTANCE])))
