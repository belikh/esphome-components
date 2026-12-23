---
title: esphome-components
summary: External ESPHome components for energy metering, RTL8720C UART, GAITEK climate control, and the blob-free esp32-open-mac radio stack.
icon: esphome
status: stable
---

## Overview

`esphome-components` holds 17 external ESPHome components. Three drive standalone hardware (`bl0939_xiao`, `ambz2_uart`, and `gaitek`). Fourteen wrap the pure-Rust, zero-blob [esp32-open-mac](https://github.com/belikh/esp32-open-mac) radio stack on ESP32-S3 and ESP32.

::graphic rule/end

## Component groups

| Group | Components | Target |
| --- | --- | --- |
| Metering and serial | `bl0939_xiao`, `ambz2_uart`, `gaitek` | ESP32-C6, RTL8720C, generic UART |
| Core radio | `openmac_wifi`, `openmac_ble`, `openmac_csi`, `openmac_sdr` | ESP32-S3 (Wi-Fi also ESP32) |
| Native 2.4 GHz and cellular | `openmac_lte`, `openmac_elrs`, `openmac_rc`, `openmac_ism24`, `openmac_ntn` | ESP32-S3 |
| Host I/Q metadata | `openmac_dect`, `openmac_dvbt` | ESP32-S3 (band info only) |
| Analytics and sensors | `openmac_counting`, `openmac_droneid`, `openmac_sensing` | ESP32-S3 |

:::see-also
- [[start/install|Install external components]]
- [[reference/openmac|OpenMAC components reference]]
:::
