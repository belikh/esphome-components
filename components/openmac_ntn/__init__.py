"""ESPHome external component for esp32-open-mac 3GPP NTN n256 S-band RX and orbit Doppler."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import esp32
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_MODE

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi", "openmac_sdr"]

CONF_ORBIT_PRESET = "orbit_preset"
CONF_FREQ_MHZ = "freq_mhz"
CONF_WINDOW_MS = "window_ms"

MODES = {
    "STATUS": 0,
    "BANDS": 1,
    "ORBIT": 2,
    "SCAN": 3,
}

openmac_ntn_ns = cg.esphome_ns.namespace("openmac_ntn")
OpenMacNtn = openmac_ntn_ns.class_("OpenMacNtn", cg.Component)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacNtn),
            cv.Optional(CONF_MODE, default="STATUS"): cv.one_of(
                *MODES.keys(), upper=True
            ),
            cv.Optional(CONF_ORBIT_PRESET, default="leo"): cv.one_of(
                "leo", "meo", "geo", lower=True
            ),
            cv.Optional(CONF_FREQ_MHZ, default=2180): cv.int_range(min=2170, max=2200),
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
    cg.add(var.set_orbit_preset(config[CONF_ORBIT_PRESET]))
    cg.add(var.set_freq_mhz(config[CONF_FREQ_MHZ]))
    cg.add(var.set_window_ms(config[CONF_WINDOW_MS]))
