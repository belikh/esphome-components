"""ESPHome external component wiring the blob-free esp32-open-mac Wi-Fi stack."""

from __future__ import annotations

import logging
import os
from pathlib import Path
import shutil
import subprocess

from esphome import automation
import esphome.codegen as cg
from esphome.components import binary_sensor, esp32
import esphome.config_validation as cv
from esphome.const import (
    CONF_ID,
    CONF_MODE,
    CONF_PATH,
    CONF_REF,
    CONF_TRIGGER_ID,
    ENTITY_CATEGORY_DIAGNOSTIC,
)
from esphome.core import CORE, EsphomeError
from esphome.helpers import write_file_if_changed

_LOGGER = logging.getLogger(__name__)

CODEOWNERS = ["@belikh"]
DEPENDENCIES = ["esp32"]
AUTO_LOAD = ["binary_sensor"]

CONF_REPO = "repo"
CONF_CHANNEL = "channel"
CONF_HT = "ht"
CONF_HT40 = "ht40"
CONF_AMPDU = "ampdu"
CONF_HW_CRYPTO = "hw_crypto"
CONF_COEX_PTI = "coex_pti"
CONF_MESH_ID = "mesh_id"
CONF_MESH_PASSPHRASE = "mesh_passphrase"
CONF_MESH_ROOT = "mesh_root"
CONF_MESH_CONNECTED = "mesh_connected"
CONF_ON_MESH_CONNECTED = "on_mesh_connected"
CONF_ON_MESH_DISCONNECTED = "on_mesh_disconnected"

DEFAULT_OPENMAC_REPO = "https://github.com/belikh/esp32-open-mac.git"
DEFAULT_OPENMAC_REF = "main"

MODES = {
    "STA": 1,
    "AP": 2,
    "APSTA": 3,
    "MESH": 0,
}

openmac_wifi_ns = cg.esphome_ns.namespace("openmac_wifi")
OpenMacWiFi = openmac_wifi_ns.class_("OpenMacWiFi", cg.Component)
MeshConnectedTrigger = openmac_wifi_ns.class_(
    "MeshConnectedTrigger", automation.Trigger.template()
)
MeshDisconnectedTrigger = openmac_wifi_ns.class_(
    "MeshDisconnectedTrigger", automation.Trigger.template()
)


def _validate_path_or_repo(config: dict) -> dict:
    if CONF_PATH in config and config[CONF_PATH]:
        resolved = CORE.relative_config_path(config[CONF_PATH])
        if not resolved.is_dir():
            raise cv.Invalid(f"esp32-open-mac path does not exist: {resolved}")
        if not (resolved / "components" / "esp_wifi").is_dir():
            raise cv.Invalid(
                f"esp32-open-mac path missing components/esp_wifi: {resolved}"
            )
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(OpenMacWiFi),
            cv.Optional(CONF_PATH): cv.string_strict,
            cv.Optional(CONF_REPO, default=DEFAULT_OPENMAC_REPO): cv.string_strict,
            cv.Optional(CONF_REF, default=DEFAULT_OPENMAC_REF): cv.string_strict,
            cv.Optional(CONF_MODE, default="STA"): cv.one_of(
                *MODES.keys(), upper=True
            ),
            cv.Optional(CONF_CHANNEL, default=1): cv.int_range(min=1, max=13),
            cv.Optional(CONF_HT, default=True): cv.boolean,
            cv.Optional(CONF_HT40, default=False): cv.boolean,
            cv.Optional(CONF_AMPDU, default=True): cv.boolean,
            cv.Optional(CONF_HW_CRYPTO, default=True): cv.boolean,
            cv.Optional(CONF_COEX_PTI): cv.boolean,
            cv.Optional(CONF_MESH_ID, default="openmac-mesh"): cv.string_strict,
            cv.Optional(CONF_MESH_PASSPHRASE, default=""): cv.string_strict,
            cv.Optional(CONF_MESH_ROOT, default=False): cv.boolean,
            cv.Optional(CONF_MESH_CONNECTED): binary_sensor.binary_sensor_schema(
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
            cv.Optional(CONF_ON_MESH_CONNECTED): automation.validate_automation(
                {
                    cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(MeshConnectedTrigger),
                }
            ),
            cv.Optional(CONF_ON_MESH_DISCONNECTED): automation.validate_automation(
                {
                    cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(
                        MeshDisconnectedTrigger
                    ),
                }
            ),
        }
    ).extend(cv.COMPONENT_SCHEMA),
    cv.only_on_esp32,
    cv.only_with_framework("esp-idf"),
    esp32.only_on_variant(
        supported=[esp32.const.VARIANT_ESP32, esp32.const.VARIANT_ESP32S3]
    ),
    _validate_path_or_repo,
)


def _ensure_openmac_checkout(repo: str, ref: str) -> Path:
    checkout_dir = CORE.relative_internal_path("openmac_wifi_src")
    if (checkout_dir / ".git").is_dir():
        _LOGGER.info("Updating esp32-open-mac checkout (%s) in %s", ref, checkout_dir)
        subprocess.run(
            ["git", "-C", str(checkout_dir), "fetch", "--depth", "1", "origin", ref],
            check=True,
        )
        subprocess.run(
            ["git", "-C", str(checkout_dir), "checkout", "--force", "FETCH_HEAD"],
            check=True,
        )
        return checkout_dir

    if checkout_dir.exists():
        shutil.rmtree(checkout_dir)
    checkout_dir.parent.mkdir(parents=True, exist_ok=True)
    _LOGGER.info("Cloning esp32-open-mac (%s @ %s) into %s", repo, ref, checkout_dir)
    subprocess.run(
        [
            "git",
            "clone",
            "--depth",
            "1",
            "--branch",
            ref,
            repo,
            str(checkout_dir),
        ],
        check=True,
    )
    return checkout_dir


def _link_or_copy_component(src: Path, dst: Path) -> None:
    if dst.is_symlink():
        if dst.resolve() == src.resolve():
            return
        dst.unlink()
    elif dst.exists():
        shutil.rmtree(dst)
    try:
        dst.symlink_to(src.resolve(), target_is_directory=True)
    except OSError:
        shutil.copytree(src, dst)


def _ensure_rust_esp_env() -> None:
    home = Path.home()
    cargo_bin = home / ".cargo" / "bin"
    if cargo_bin.is_dir():
        current_path = os.environ.get("PATH", "")
        path_parts = current_path.split(os.pathsep) if current_path else []
        cargo_str = str(cargo_bin)
        if cargo_str not in path_parts:
            os.environ["PATH"] = os.pathsep.join([cargo_str, *path_parts])

    esp_toolchain = home / ".rustup" / "toolchains" / "esp"
    if esp_toolchain.is_dir():
        if not os.environ.get("LIBCLANG_PATH"):
            clang_libs = sorted(
                esp_toolchain.glob("xtensa-esp32-elf-clang/*/esp-clang/lib")
            )
            if clang_libs:
                os.environ["LIBCLANG_PATH"] = str(clang_libs[-1])
        xtensa_bins = sorted(esp_toolchain.glob("xtensa-esp-elf/*/xtensa-esp-elf/bin"))
        if xtensa_bins:
            bin_str = str(xtensa_bins[-1])
            current_path = os.environ.get("PATH", "")
            path_parts = current_path.split(os.pathsep) if current_path else []
            if bin_str not in path_parts:
                os.environ["PATH"] = os.pathsep.join([bin_str, *path_parts])


def _write_wpa_supplicant_stub(stub_dir: Path) -> None:
    if stub_dir.is_symlink():
        stub_dir.unlink()
    include_dir = stub_dir / "include"
    include_dir.mkdir(parents=True, exist_ok=True)
    write_file_if_changed(
        stub_dir / "CMakeLists.txt",
        'idf_component_register(INCLUDE_DIRS "include")\n',
    )
    write_file_if_changed(stub_dir / "Kconfig", "")
    write_file_if_changed(
        include_dir / "esp_eap_client.h",
        "#pragma once\n#include \"esp_err.h\"\n",
    )
    write_file_if_changed(
        include_dir / "esp_wpa2.h",
        "#pragma once\n#include \"esp_err.h\"\n",
    )


def _write_openmac_hal_component(repo_dir: Path, hal_dir: Path) -> None:
    hal_dir.mkdir(parents=True, exist_ok=True)
    main_dir = repo_dir / "main"
    main_posix = main_dir.resolve().as_posix()

    if (main_dir / "hardware.c").is_file():
        # Legacy C-HAL checkouts of esp32-open-mac
        csi_src = f'        "{main_posix}/csi.c"\n' if (main_dir / "csi.c").is_file() else ""
        cmake_text = f"""\
idf_component_register(
    SRCS
        "{main_posix}/hardware.c"
        "{main_posix}/hwinit.c"
        "{main_posix}/coex.c"
        "{main_posix}/coex_pti.c"
{csi_src}    INCLUDE_DIRS
        "{main_posix}"
    REQUIRES
        esp_phy
        esp_timer
        80211_mac_rust
        esp_wifi
    PRIV_REQUIRES
        esp_driver_gpio
        esp_event
        esp_hw_support
        esp_pm
        esp_rom
        esp_system
        hal
        lwip
        mbedtls
        esp_coex
        soc
        xtensa
)

target_link_libraries(${{COMPONENT_LIB}} INTERFACE "-u rs_crypto_zeroize")
"""
    else:
        # 100% pure-Rust esp32-open-mac workspace (HAL/PHY/Wi-Fi all in libopenmac_firmware.a)
        cmake_text = f"""\
idf_component_register(
    INCLUDE_DIRS
        "{main_posix}"
    REQUIRES
        esp_phy
        esp_timer
        80211_mac_rust
        esp_wifi
)

target_link_libraries(${{COMPONENT_LIB}} INTERFACE "-u rs_crypto_zeroize")
"""
    write_file_if_changed(hal_dir / "CMakeLists.txt", cmake_text)

    kconfig_src = main_dir / "Kconfig"
    if kconfig_src.is_file():
        write_file_if_changed(
            hal_dir / "Kconfig", kconfig_src.read_text(encoding="utf-8")
        )


async def to_code(config: dict) -> None:
    if config.get(CONF_PATH):
        repo_dir = CORE.relative_config_path(config[CONF_PATH]).resolve()
    else:
        try:
            repo_dir = _ensure_openmac_checkout(config[CONF_REPO], config[CONF_REF])
        except subprocess.CalledProcessError as err:
            raise EsphomeError(
                f"Failed to fetch esp32-open-mac repository {config[CONF_REPO]}: {err}"
            ) from err

    for rel in (
        "components/esp_wifi",
        "components/esp_phy",
        "components/80211_mac_rust",
    ):
        if not (repo_dir / rel).exists():
            raise EsphomeError(f"Missing {rel} in esp32-open-mac directory: {repo_dir}")
    if not (
        (repo_dir / "main" / "hardware.c").is_file()
        or (repo_dir / "rust" / "openmac-firmware" / "Cargo.toml").is_file()
    ):
        raise EsphomeError(
            f"Missing main/hardware.c or rust/openmac-firmware/Cargo.toml in {repo_dir}"
        )

    _ensure_rust_esp_env()

    components_dir = CORE.relative_build_path("components")
    components_dir.mkdir(parents=True, exist_ok=True)
    for name in ("esp_wifi", "esp_phy", "80211_mac_rust", "wifi_provisioning"):
        src_comp = repo_dir / "components" / name
        if src_comp.is_dir():
            _link_or_copy_component(src_comp, components_dir / name)

    _write_wpa_supplicant_stub(components_dir / "wpa_supplicant")
    _write_openmac_hal_component(repo_dir, components_dir / "openmac_hal")

    esp32.add_src_cmake("target_link_libraries(${COMPONENT_LIB} PUBLIC idf::openmac_hal)")
    esp32.include_builtin_idf_component("esp_wifi")
    esp32.include_builtin_idf_component("esp_phy")

    # Zero-blob configuration
    esp32.add_idf_sdkconfig_option("CONFIG_APP_NO_BLOBS", True)
    esp32.add_idf_sdkconfig_option("CONFIG_BT_ENABLED", False)
    esp32.add_idf_sdkconfig_option("CONFIG_ESP_COEX_SW_COEXIST_ENABLE", False)

    # MbedTLS primitives required by 802.11s SAE / AMPE / CCMP / BIP / WPA3
    esp32.require_mbedtls_ecp()
    esp32.require_mbedtls_tls_extras(["CONFIG_MBEDTLS_CCM_C"])
    esp32.add_idf_sdkconfig_option("CONFIG_MBEDTLS_ECP_DP_SECP256R1_ENABLED", True)
    esp32.add_idf_sdkconfig_option("CONFIG_MBEDTLS_CCM_C", True)
    esp32.add_idf_sdkconfig_option("CONFIG_MBEDTLS_CMAC_C", True)
    esp32.add_idf_sdkconfig_option("CONFIG_MBEDTLS_HKDF_C", True)

    variant = esp32.get_esp32_variant()
    if variant == esp32.const.VARIANT_ESP32S3:
        esp32.add_idf_sdkconfig_option("CONFIG_ESP_PHY_ENABLE_USB", True)

    mode = config[CONF_MODE]
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_MODE_MESH", mode == "MESH")
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_MODE_STA", mode == "STA")
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_MODE_AP", mode == "AP")
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_MODE_APSTA", mode == "APSTA")
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_MESH_CHANNEL", config[CONF_CHANNEL])
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_HT_ENABLE", config[CONF_HT])
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_HT40_ENABLE", config[CONF_HT40])
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_AMPDU_ENABLE", config[CONF_AMPDU])
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_HW_CRYPTO_ENABLE", config[CONF_HW_CRYPTO])
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_BENCH_CLI", False)

    coex_pti = config.get(CONF_COEX_PTI)
    if coex_pti is None:
        coex_pti = variant == esp32.const.VARIANT_ESP32S3
    esp32.add_idf_sdkconfig_option("CONFIG_OPENMAC_COEX_PTI_ENABLE", coex_pti)

    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_mode(MODES[mode]))
    cg.add(var.set_channel(config[CONF_CHANNEL]))
    cg.add(var.set_mesh_config(config[CONF_MESH_ID], config[CONF_MESH_PASSPHRASE], config[CONF_MESH_ROOT]))
    cg.add(var.set_standalone_init("wifi" not in CORE.config))

    if CONF_MESH_CONNECTED in config:
        sens = await binary_sensor.new_binary_sensor(config[CONF_MESH_CONNECTED])
        cg.add(var.set_mesh_connected_sensor(sens))

    for conf in config.get(CONF_ON_MESH_CONNECTED, []):
        trig = cg.new_Pvariable(conf[CONF_TRIGGER_ID], var)
        await automation.build_automation(trig, [], conf)

    for conf in config.get(CONF_ON_MESH_DISCONNECTED, []):
        trig = cg.new_Pvariable(conf[CONF_TRIGGER_ID], var)
        await automation.build_automation(trig, [], conf)
