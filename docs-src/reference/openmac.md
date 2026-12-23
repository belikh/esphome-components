---
title: OpenMAC components
summary: Reference for the 14 ESPHome components wrapping esp32-open-mac.
order: 10
icon: signal
audience: developers
status: stable
---

## Core radio components

| Component | Dependencies | Purpose | Key options |
| --- | --- | --- | --- |
| `openmac_wifi` | `esp32` | Zero-blob STA, AP, AP+STA, and 802.11s mesh | `mode`, `channel`, `ht`, `ht40`, `ampdu`, `hw_crypto`, `coex_pti` |
| `openmac_ble` | `esp32`, `openmac_wifi` | RW-BLE 5.0 advertising, GATT server, and scanner | `mode` (`OFF`, `ADV`, `GATT`, `SCAN`), `name`, `tx_power_index` |
| `openmac_csi` | `esp32`, `openmac_wifi` | Inline CSI extraction and `AQCI` v1.1 UDP stream | `target_ip`, `port`, `sweep`, `filter`, `gain_lock`, `loop_ccw` |
| `openmac_sdr` | `esp32`, `openmac_wifi` | RX-only 2.0 to 2.8 GHz SDR control and LTE scan | `freq_mhz`, `bw_mhz`, `auto_gain`, `gain_index`, `fofs_khz`, `apply_ctdo` |

## Protocol and band components

These components call `openmac_{lte,elrs,rc,ism,dect,ntn,dvbt}_exec` in `esp32-open-mac/rust/openmac-app/src/esphome_ffi.rs`.

| Component | Band | Key options | Notes |
| --- | --- | --- | --- |
| `openmac_lte` | B1/B7/B40/B41 | `mode` (`STATUS`, `BANDS`, `MIB`, `SIB`, `LOOPBACK`), `freq_mhz`, `window_ms` | Uses `openmac_sdr` |
| `openmac_elrs` | 2.4 GHz | `freq_mhz`, `window_ms`, `scan_on_boot` | Rejects sub-GHz native tuning |
| `openmac_rc` | 2.4 GHz | `freq_mhz`, `window_ms`, `scan_on_boot` | Auto-scans DSMX, FASST, AFHDS-2A, ACCST D16 |
| `openmac_ism24` | 2.4 GHz | `mode` (`STATUS`, `ESB`, `ANT`), `freq_mhz`, `rate_mbps`, `ant_channel` | Nordic ESB and ANT+ |
| `openmac_ntn` | n256 S-band | `mode` (`STATUS`, `BANDS`, `ORBIT`, `SCAN`), `orbit_preset`, `freq_mhz` | LEO, MEO, GEO Doppler math |
| `openmac_dect` | 1880 to 1930 MHz | `mode` (`STATUS`, `BANDS`) | Band info only; outside native S3 PLL |
| `openmac_dvbt` | VHF / UHF | `mode` (`STATUS`, `BANDS`) | Band info only; outside native S3 PLL |

## Analytics and Home Assistant sensors

These three components call `openmac_esphome_hooks_init()` during `setup()`. Live BLE advertisement packets feed `openmac_counting` and `openmac_droneid`. Live `AQCI` v1.1 CSI datagrams feed `openmac_sensing`. All shared state uses atomic spinlocks across Core 0 and Core 1.

| Component | Binary sensors | Numeric sensors | Default interval |
| --- | --- | --- | --- |
| `openmac_counting` | None | `wifi_count`, `ble_count`, `total_count`, `dwell_mean` | `10s` |
| `openmac_droneid` | `detected` | `packets`, `latitude`, `longitude`, `altitude` | `5s` |
| `openmac_sensing` | `presence`, `motion` | `confidence`, `distance` | `2s` |

```yaml title="Analytics example"
openmac_ble:
  mode: SCAN

openmac_csi:
  sweep: HT20

openmac_counting:
  total_count:
    name: "Nearby devices"

openmac_droneid:
  detected:
    name: "Drone detected"

openmac_sensing:
  presence:
    name: "Room occupied"
  motion:
    name: "Room motion"
```

:::note Verification limit
The `openmac_*` components are verified by Rust host tests, `py_compile`, and static hygiene checks. Full ESPHome YAML compilation against `esp32s3` has not yet run on a host with the `esphome` CLI installed.
:::
