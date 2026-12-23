"""ESPHome external component for pure-Rust esp32-open-mac 2.4 GHz Nordic ESB and ANT+."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import esp32
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_MODE

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi", "openmac_sdr"]

CONF_FREQ_MHZ = "freq_mhz"
CONF_RATE_MBPS = "rate_mbps"
CONF_ANT_CHANNEL = "ant_channel"
CONF_WINDOW_MS = "window_ms"

MODES = {
    "STATUS": 0,
    "ESB": 1,
    "ANT": 2,
}

openmac_ism24_ns = cg.esphome_ns.namespace("openmac_ism24")
OpenMacIsm24 = openmac_ism24_ns.class_("OpenMacIsm24", cg.Component)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacIsm24),
            cv.Optional(CONF_MODE, default="STATUS"): cv.one_of(
                *MODES.keys(), upper=True
            ),
            cv.Optional(CONF_FREQ_MHZ, default=2402): cv.int_range(min=2400, max=2484),
            cv.Optional(CONF_RATE_MBPS, default=2): cv.one_of(1, 2, int=True),
            cv.Optional(CONF_ANT_CHANNEL, default=57): cv.int_range(min=0, max=124),
            cv.Optional(CONF_WINDOW_MS, default=20): cv.int_range(min=5, max=2000),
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
    cg.add(var.set_rate_mbps(config[CONF_RATE_MBPS]))
    cg.add(var.set_ant_channel(config[CONF_ANT_CHANNEL]))
    cg.add(var.set_window_ms(config[CONF_WINDOW_MS]))
