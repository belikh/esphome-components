"""ESPHome external component for the pure-Rust esp32-open-mac 2.4 GHz ELRS receiver."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import esp32
import esphome.config_validation as cv
from esphome.const import CONF_ID

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi", "openmac_sdr"]

CONF_FREQ_MHZ = "freq_mhz"
CONF_WINDOW_MS = "window_ms"
CONF_SCAN_ON_BOOT = "scan_on_boot"

openmac_elrs_ns = cg.esphome_ns.namespace("openmac_elrs")
OpenMacElrs = openmac_elrs_ns.class_("OpenMacElrs", cg.Component)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacElrs),
            cv.Optional(CONF_FREQ_MHZ, default=2440): cv.int_range(min=2400, max=2484),
            cv.Optional(CONF_WINDOW_MS, default=20): cv.int_range(min=5, max=2000),
            cv.Optional(CONF_SCAN_ON_BOOT, default=False): cv.boolean,
        }
    ).extend(cv.COMPONENT_SCHEMA),
    cv.only_on_esp32,
    cv.only_with_framework("esp-idf"),
    esp32.only_on_variant(supported=[esp32.const.VARIANT_ESP32S3]),
)


async def to_code(config: dict) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_freq_mhz(config[CONF_FREQ_MHZ]))
    cg.add(var.set_window_ms(config[CONF_WINDOW_MS]))
    cg.add(var.set_scan_on_boot(config[CONF_SCAN_ON_BOOT]))
