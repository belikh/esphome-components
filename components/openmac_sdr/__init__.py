"""ESPHome external component for the ESP32-S3 native 2.0 to 2.8 GHz RX-only SDR engine."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import esp32
import esphome.config_validation as cv
from esphome.const import CONF_ID

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi"]

CONF_FREQ_MHZ = "freq_mhz"
CONF_BW_MHZ = "bw_mhz"
CONF_AUTO_GAIN = "auto_gain"
CONF_GAIN_INDEX = "gain_index"
CONF_FOFS_KHZ = "fofs_khz"
CONF_APPLY_CTDO = "apply_ctdo"

openmac_sdr_ns = cg.esphome_ns.namespace("openmac_sdr")
OpenMacSdr = openmac_sdr_ns.class_("OpenMacSdr", cg.Component)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacSdr),
            cv.Optional(CONF_FREQ_MHZ, default=2412): cv.int_range(min=2000, max=2800),
            cv.Optional(CONF_BW_MHZ, default=20): cv.int_range(min=1, max=40),
            cv.Optional(CONF_AUTO_GAIN, default=True): cv.boolean,
            cv.Optional(CONF_GAIN_INDEX, default=40): cv.int_range(min=0, max=127),
            cv.Optional(CONF_FOFS_KHZ, default=0): cv.int_range(min=-5000, max=5000),
            cv.Optional(CONF_APPLY_CTDO, default=False): cv.boolean,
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
    cg.add(var.set_bw_mhz(config[CONF_BW_MHZ]))
    cg.add(var.set_gain(config[CONF_AUTO_GAIN], config[CONF_GAIN_INDEX]))
    cg.add(var.set_fofs_khz(config[CONF_FOFS_KHZ]))
    cg.add(var.set_apply_ctdo(config[CONF_APPLY_CTDO]))
