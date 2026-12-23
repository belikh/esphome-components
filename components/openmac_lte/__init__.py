"""ESPHome external component for the pure-Rust esp32-open-mac LTE UE/SDR stack."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import esp32
import esphome.config_validation as cv
from esphome.const import CONF_ID

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi", "openmac_sdr"]

CONF_MODE = "mode"
CONF_FREQ_MHZ = "freq_mhz"
CONF_WINDOW_MS = "window_ms"

MODES = {
    "STATUS": 0,
    "BANDS": 1,
    "MIB": 2,
    "SIB": 3,
    "LOOPBACK": 4,
}

openmac_lte_ns = cg.esphome_ns.namespace("openmac_lte")
OpenMacLte = openmac_lte_ns.class_("OpenMacLte", cg.Component)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacLte),
            cv.Optional(CONF_MODE, default="STATUS"): cv.one_of(
                *MODES.keys(), upper=True
            ),
            cv.Optional(CONF_FREQ_MHZ, default=2160): cv.int_range(min=2000, max=2800),
            cv.Optional(CONF_WINDOW_MS, default=30): cv.int_range(min=5, max=2000),
        }
    ).extend(cv.COMPONENT_SCHEMA),
    cv.only_on_esp32,
    cv.only_with_framework("esp-idf"),
    esp32.only_on_variant(supported=[esp32.const.VARIANT_ESP32S3]),
)


async def to_code(config: dict) -> None:
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_mode(MODES[config[CONF_MODE]]))
    cg.add(var.set_freq_mhz(config[CONF_FREQ_MHZ]))
    cg.add(var.set_window_ms(config[CONF_WINDOW_MS]))
