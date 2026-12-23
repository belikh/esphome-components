"""ESPHome external component for esp32-open-mac CSI extraction and AQCI v1.1 streaming."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import esp32
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_PORT

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi"]

CONF_TARGET_IP = "target_ip"
CONF_SWEEP = "sweep"
CONF_FILTER = "filter"
CONF_GAIN_LOCK = "gain_lock"
CONF_LOOP_CCW = "loop_ccw"
CONF_PEER_MIN_MS = "peer_min_ms"
CONF_GLOBAL_MIN_MS = "global_min_ms"
CONF_BEACON_MS = "beacon_ms"

SWEEP_MODES = {
    "OFF": 0,
    "HT20": 1,
    "HT40": 2,
}

FILTER_MODES = {
    "ALL": 0,
    "HT": 1,
    "PROBE": 2,
}

openmac_csi_ns = cg.esphome_ns.namespace("openmac_csi")
OpenMacCsi = openmac_csi_ns.class_("OpenMacCsi", cg.Component)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacCsi),
            cv.Optional(CONF_TARGET_IP, default=""): cv.string_strict,
            cv.Optional(CONF_PORT, default=9100): cv.port,
            cv.Optional(CONF_SWEEP, default="OFF"): cv.one_of(
                *SWEEP_MODES.keys(), upper=True
            ),
            cv.Optional(CONF_FILTER, default="ALL"): cv.one_of(
                *FILTER_MODES.keys(), upper=True
            ),
            cv.Optional(CONF_GAIN_LOCK): cv.int_range(min=0, max=127),
            cv.Optional(CONF_LOOP_CCW, default=False): cv.boolean,
            cv.Optional(CONF_PEER_MIN_MS, default=40): cv.int_range(min=1, max=60000),
            cv.Optional(CONF_GLOBAL_MIN_MS, default=15): cv.int_range(min=1, max=60000),
            cv.Optional(CONF_BEACON_MS, default=0): cv.int_range(min=0, max=60000),
        }
    ).extend(cv.COMPONENT_SCHEMA),
    cv.only_on_esp32,
    cv.only_with_framework("esp-idf"),
    esp32.only_on_variant(supported=[esp32.const.VARIANT_ESP32S3]),
)


async def to_code(config: dict) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_target(config[CONF_TARGET_IP], config[CONF_PORT]))
    cg.add(var.set_sweep(SWEEP_MODES[config[CONF_SWEEP]]))
    cg.add(var.set_filter(FILTER_MODES[config[CONF_FILTER]]))
    cg.add(var.set_loop_ccw(config[CONF_LOOP_CCW]))
    cg.add(var.set_rate_limit(config[CONF_PEER_MIN_MS], config[CONF_GLOBAL_MIN_MS]))
    cg.add(var.set_beacon_ms(config[CONF_BEACON_MS]))
    if CONF_GAIN_LOCK in config:
        cg.add(var.set_gain_lock(True, config[CONF_GAIN_LOCK]))
