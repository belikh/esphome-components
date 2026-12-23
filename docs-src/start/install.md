---
title: Install
summary: Add esphome-components to an ESPHome YAML configuration.
order: 10
icon: download
audience: users
status: stable
---

## Add the source

Add the repository under `external_components` and list only the components your device needs.

```yaml title="ESPHome YAML"
external_components:
  - source: github://belikh/esphome-components
    components: [openmac_wifi, openmac_ble, openmac_csi, openmac_sensing]
```

## Requirements for OpenMAC components

Every `openmac_*` component requires the `esp-idf` framework and `CONFIG_APP_NO_BLOBS=y`. You also need the `+esp` Xtensa Rust toolchain from `espup` with `LIBCLANG_PATH` set on the build host.

```yaml title="ESP32-S3 framework block"
esp32:
  board: esp32-s3-devkitc-1
  variant: esp32s3
  framework:
    type: esp-idf
    version: 5.5.2
    sdkconfig_options:
      CONFIG_APP_NO_BLOBS: "y"
```

All `openmac_*` components except `openmac_wifi` depend on `openmac_wifi` to fetch and link `esp32-open-mac`.
