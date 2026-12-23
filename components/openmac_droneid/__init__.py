"""ESPHome external component for esp32-open-mac ASTM F3411 OpenDroneID decoding."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import binary_sensor, esp32, sensor
import esphome.config_validation as cv
from esphome.const import CONF_ID, UNIT_DEGREES, UNIT_METER

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi"]
AUTO_LOAD = ["binary_sensor", "sensor"]

CONF_DETECTED = "detected"
CONF_PACKETS = "packets"
CONF_LATITUDE = "latitude"
CONF_LONGITUDE = "longitude"
CONF_ALTITUDE = "altitude"

openmac_droneid_ns = cg.esphome_ns.namespace("openmac_droneid")
OpenMacDroneId = openmac_droneid_ns.class_("OpenMacDroneId", cg.PollingComponent)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacDroneId),
            cv.Optional(CONF_DETECTED): binary_sensor.binary_sensor_schema(),
            cv.Optional(CONF_PACKETS): sensor.sensor_schema(accuracy_decimals=0),
            cv.Optional(CONF_LATITUDE): sensor.sensor_schema(
                unit_of_measurement=UNIT_DEGREES, accuracy_decimals=6
            ),
            cv.Optional(CONF_LONGITUDE): sensor.sensor_schema(
                unit_of_measurement=UNIT_DEGREES, accuracy_decimals=6
            ),
            cv.Optional(CONF_ALTITUDE): sensor.sensor_schema(
                unit_of_measurement=UNIT_METER, accuracy_decimals=1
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
    if CONF_DETECTED in config:
        cg.add(var.set_detected_sensor(await binary_sensor.new_binary_sensor(config[CONF_DETECTED])))
    if CONF_PACKETS in config:
        cg.add(var.set_packets_sensor(await sensor.new_sensor(config[CONF_PACKETS])))
    if CONF_LATITUDE in config:
        cg.add(var.set_latitude_sensor(await sensor.new_sensor(config[CONF_LATITUDE])))
    if CONF_LONGITUDE in config:
        cg.add(var.set_longitude_sensor(await sensor.new_sensor(config[CONF_LONGITUDE])))
    if CONF_ALTITUDE in config:
        cg.add(var.set_altitude_sensor(await sensor.new_sensor(config[CONF_ALTITUDE])))
