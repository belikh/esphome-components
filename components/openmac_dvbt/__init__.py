"""ESPHome external component for esp32-open-mac DVB-T metadata and band plans."""

from __future__ import annotations

import esphome.codegen as cg
from esphome.components import esp32
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_MODE

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32", "openmac_wifi", "openmac_sdr"]

MODES = {
    "STATUS": 0,
    "BANDS": 1,
}

openmac_dvbt_ns = cg.esphome_ns.namespace("openmac_dvbt")
OpenMacDvbt = openmac_dvbt_ns.class_("OpenMacDvbt", cg.Component)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacDvbt),
            cv.Optional(CONF_MODE, default="STATUS"): cv.one_of(
                *MODES.keys(), upper=True
            ),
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
