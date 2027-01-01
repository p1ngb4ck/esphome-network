# Configuration reference

New options of ESPHome's network components; everything else is as documented on
[esphome.io](https://esphome.io/components/). The first steps are in [README.md](README.md).

## `network`

| Option | Default | Description |
|---|---|---|
| `priority` | - | Interfaces in order: `ethernet`, `wifi`, `usb_ethernet`, `usb_wifi`, `spi_ethernet`. The first connected one carries the default route and DNS. The order can be changed at runtime and is saved. |
| `on_active_interface` | - | ESP32, more than one interface: the active interface changed. |
| `name_from_nvs` | - | ESP32: name and friendly name from the internal NVS (one firmware for many devices): `namespace` (required), keys `name` (`name`), `friendly_name` (`friendly_name`), `name_suffix` / `friendly_name_suffix` (appended, `""`). Used by wifi, ethernet, mdns, api, captive_portal, improv_serial and web_server. |

When another interface's address change clears the DNS servers, those of the default interface are written back.

```yaml
network:
  priority:
    - ethernet
    - wifi
    - usb_ethernet
  on_active_interface:
    - logger.log: active interface changed
  name_from_nvs:
    namespace: device
```

## `wifi`

| Option | Default | Description |
|---|---|---|
| `saved_networks` | - | ESP32: room for 1-16 networks that can be added / removed at runtime (and are saved), beside the configured ones. |
| `on_scan_results` | - | A scan finished; the results are available to lambdas / UIs (a browse scan does not disconnect). |

## `ethernet`

No new options. At runtime: on / off and the address (DHCP or manual) are changeable and saved; the YAML
`manual_ip` becomes the NVS default; DHCP is not restarted without a link; the EMAC driver runs only while it has a
link and no interface of higher priority is connected.

## `spi_ethernet`

An SPI Ethernet chip as an interface of its own, beside `ethernet` (which exists once per build), WiFi and
`usb_ethernet`. ESP32 with ESP-IDF; needs a hardware bus of `spi` from
[esphome-storage-drivers](https://github.com/p1ngb4ck/esphome-storage-drivers).

| Option | Default | Description |
|---|---|---|
| `type` | required | The chip: `W5500`, `DM9051`, `ENC28J60`, `CH390` or `KSZ8851SNL`. |
| `spi_id` | the only bus | The SPI bus; other devices can share it. |
| `cs_pin` | required | Chip select. |
| `interrupt_pin` | - | Interrupt pin. |
| `polling_interval` | `10ms` without `interrupt_pin` | How often the chip is asked; not together with `interrupt_pin`. |
| `reset_pin` | - | Reset pin. |
| `clock_speed` | `26.67` | SPI clock in MHz, 8-80. |
| `manual_ip` | DHCP | `static_ip`, `gateway`, `subnet` (required), `dns1`, `dns2`. |

```yaml
spi:
  - id: eth_bus
    clk_pin: GPIO18
    mosi_pin: GPIO21
    miso_pin: GPIO14

spi_ethernet:
  type: W5500
  spi_id: eth_bus
  cs_pin: GPIO13
  interrupt_pin: GPIO4

network:
  priority: [ethernet, spi_ethernet]
```

Conditions: `spi_ethernet.is_connected`, `spi_ethernet.link_up`. The action `spi_ethernet.read` runs `on_read` with
`connected`, `link`, `ip`, `speed`, `full_duplex`, `bus`, `cs_pin` and `state`.

## `improv_serial`

| Option | Default | Description |
|---|---|---|
| `identity` | - | ESP32: name, friendly name and the access point's settings are read and set over serial, stored in the NVS `namespace` (required; pair with `network: name_from_nvs` of the same namespace). |

| RPC | What |
|---|---|
| 0x80 | The interfaces in priority order: on / off, DHCP or the manual address. |
| 0x81 | Set the priority order. |
| 0x82 | Switch an interface on or off. |
| 0x83 | Ethernet: DHCP or a manual address. |
| 0x84 | A WiFi network with DHCP or a manual address. |
| 0x85 / 0x86 | With `identity`: read / set name and friendly name. |
| 0x89 / 0x8A | With `identity`: read / set the access point: on / off, name, password, setup page. |
| 0x8C | With `identity`: partition, version, NVS usage, uptime. |
| 0x8D / 0x8E | With `identity`: list / erase NVS entries. |
| 0x8F / 0x90 | With `identity` and `nvs`: request a policy for the next boot / reset the NVS. |

## `api`

| Option | Default | Description |
|---|---|---|
| `encryption: generate_key` | `false` | The device makes a random key when none is configured or stored, and keeps it. |
| `camera_source` | - | With a CSI and a USB camera: which one the API shows, `CSI` or `USB`. |

`encryption: key` may be empty, for a key set later. Encryption needs `noise` from
[esphome-uart-tcp](https://github.com/p1ngb4ck/esphome-uart-tcp).

## `mqtt`

| Option | Default | Description |
|---|---|---|
| `broker` | `""` | May be left out: the broker is then set at runtime. |
| `tls` | `false` | ESP32: TLS to the broker; without a CA the built-in CA bundle verifies it. |
| `tls_ca` | `""` | ESP32: name of the broker's CA certificate in the store of `cert_store` ([esphome-cert-store](https://github.com/p1ngb4ck/esphome-cert-store)). |
| `tls_client_certificate` | `""` | ESP32: name of the device's certificate and key in the same store. |

```yaml
mqtt:
  broker: mqtt.local
  port: 8883
  tls: true
  tls_ca: home-ca
```

Which way each entity reaches Home Assistant (API, MQTT) is part of the package system: `api_core` in
[esphome-package-manager](https://github.com/p1ngb4ck/esphome-package-manager).

## `esp32_hosted`

For one firmware on boards that connect the coprocessor differently: with `spi_runtime: true` on `type: sdio` every
transport is built in, and `transport` is a value applied at start instead of a build choice.

| Option | Default | Description |
|---|---|---|
| `spi_runtime` | `false` | Build SDIO and both SPI transports in. |
| `transport` | `sdio` | With `spi_runtime`: `sdio`, `spi` (full duplex) or `spi_hd` (half duplex). |
| `spi_hd_lines` | `4` | Data lines of `spi_hd`: `1`, `2` or `4`. |
| `coprocessor_flash` | `4` | Flash of the coprocessor in MB, 2-128. |
| `mosi_pin`, `miso_pin`, `cs_pin`, `handshake_pin`, `data_ready_pin`, `spi_mode`, `frequency` | - | The SPI transport, as with `type: spi`; `spi_hd` needs `cs_pin` and `data_ready_pin`. |
| `c6_clk_pin`, `c6_mosi_pin`, `c6_miso_pin`, `c6_cs_pin`, `c6_handshake_pin`, `c6_data_ready_pin`, `c6_d0_pin` - `c6_d3_pin` | `-1` | ESP32-C6 coprocessor: its own GPIOs of the SPI transport. |

## `esp32_hosted` update sources

The `update` platform for the ESP32-C6 (or other co-processor) firmware takes a `type`:

| Type | Options |
|---|---|
| `embedded` | `path` (a file next to the YAML) or `url` (downloaded at build time), `sha256` (required). |
| `http` | `source` (a manifest URL), the usual `update_interval`; `releases` (`false`), see [below](#released-firmware-stock-or-bluetooth-offload). |
| `storage` | `source` (an image or a `.json` manifest on a storage), `sha256` (required for an image). |

Every type also takes `on_progress` (`x`: percent), `on_change` (something of the update changed) and `serial`: the
coprocessor's firmware written over a UART to its boot loader, with `baud_rate` (`460800`) and `enabled` (`false`, the
default of the runtime setting). The action `esp32_hosted.update_source` takes the source from a `text` entity,
`esp32_hosted.serial_read` / `esp32_hosted.serial_set` read and set the serial route (on / off, port, boot pin).

Several entities can exist in one build; installs run as one non-blocking sequence. All files are loaded and checked
before WiFi stops.

```yaml
update:
  - platform: esp32_hosted
    name: C6 firmware
    type: http
    source: https://esphome.github.io/esp-hosted-firmware/manifest/esp32c6.json
  - platform: esp32_hosted
    name: C6 firmware from SD
    type: storage
    source: /sdcard/firmware/c6.bin
```

### Released firmware, stock or Bluetooth offload

With `releases: true` one `http` entity does all of it: it reads a list of released firmware and offers the one that
fits the coprocessor and the settings, which are kept on the device. The list comes from `source`; with
`package_manager` also from `coprocessor-updates.json` of its repositories, then `source` is optional. A `.json` list on
a storage can take its place at runtime (`esp32_hosted.update_source`). Needs `storage`
([esphome-storage-interface](https://github.com/p1ngb4ck/esphome-storage-interface)).

- The kind is the official firmware (stock) or the one with Bluetooth offload
  ([p4-c6-xbt](https://github.com/p1ngb4ck/p4-c6-xbt)). Offload is not offered when the coprocessor is known to have
  less than 4 MB of flash; for a smaller one set `coprocessor_flash` of [`esp32_hosted`](#esp32_hosted), since the stock
  firmware does not report its size.
- When it checks is the setting `check`, daily until it is changed; `update_interval` has no effect. The channel starts
  as stable.
- `time_id`: the clock the daily and weekly checks go by; taken by itself when there is a `time:`.

The `select` platform `esp32_hosted` (`update_id`) shows the kind as an entity: `Official (stock)` or
`Bluetooth offload`.

| Action | Options |
|---|---|
| `esp32_hosted.update_read` | `on_read`: an automation with the state (`running`, `installed`, `offer`, `kind`, `change`, `offload_fits`, `check`, `channel`, `automatic`, `checking`, `step`, `percent`, `last`, `next`, `note`, `wired`, `offer_channel`). |
| `esp32_hosted.update_set` | `kind` (`1` stock, `2` offload, `0` as it is), `check` (`0` never, `1` at start, `2` daily, `3` weekly), `channel` (`0` stable, `1` beta, `2` dev), `automatic` (install a newer version of the same kind by itself). |

```yaml
update:
  - platform: esp32_hosted
    id: coprocessor_update
    name: Coprocessor firmware
    type: http
    releases: true
    source: https://example.org/coprocessor-updates.json

select:
  - platform: esp32_hosted
    name: Coprocessor firmware kind
    update_id: coprocessor_update
```

## `boot_announce`

A receiver waiting for a device to come back (after a restart, an OTA update, a crash) gets the boot's facts at once:
`boot_announce.watch` sets a mark in RTC memory; after the next boot, once the network is up, the device sends a UDP
packet (through a `udp` component) and repeats it until the receiver acknowledges it. Needs `udp:`.

| Option | Description |
|---|---|
| `udp_id` | The `udp` component (its addresses and port). |

`boot_announce.watch` arms the announcement for the next boot.

```yaml
udp:
  id: boot_udp
  addresses: [192.168.1.20]
  port: 18512

boot_announce:
  udp_id: boot_udp
```
