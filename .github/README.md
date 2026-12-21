# nura-dipper: Nura for the Xiaomi Mi 8

[Nura](https://gitlab.nura.eco/nura/pmaports) (a postmarketOS-based distribution) for the
**Xiaomi Mi 8 (dipper, Snapdragon 845)**, kept as close to Nura as possible.

This repository is Nura's `pmaports` with a few commits on top. Each branch builds on the one before it:

| Branch | What it adds |
|---|---|
| `nura-dipper` (default) | Mi 8 support only: kernel patches, device tree, `device-xiaomi-dipper`, firmware recipe |
| `nura-dipper-console` | An optional phone-screen console for headless use: terminal, status line, on-screen keyboard, power-key screen control, battery and network helpers |

Upstream Nura's own README is [`README.md`](../README.md) in the repository root.

## Status

Runs 24/7 on one Mi 8 as a small home server (Docker, Cloudflare tunnel) since December 2026.

Tested on this phone:

- Display and touch (Samsung EA8074 panel; the top 90 rows stay free for the notch)
- Wi-Fi (WCN3990; power save off, fixed MAC address from the serial number)
- USB networking and USB-C detection (PMI8998 Type-C driver), charging, battery level
- Bluetooth (WCN3990 with the generic NVM; scanning finds BR/EDR and LE devices)
- Vibration motor (PMI8998 haptics, `/dev/input/event*` named `spmi_haptics`, on kernel 7.3+ `pmi8998_haptics`)
- Long uptime: the hard hangs are fixed (missing `tz_mem` reservation), see [stability](../docs/dipper/stability.md)

Reported working by [debian-dipper](https://github.com/2114460639/debian-dipper), with the same kernel patches,
but not tested here: modem / mobile data, audio, OTG, USB PD charging.

Not tested: camera, sensors, calls.

## Quick start

```sh
git clone -b nura-dipper https://github.com/LisTo4ek/nura-dipper.git pmaports
cd pmaports/device/testing/firmware-xiaomi-dipper && ./make-firmware-tarball.sh <root|adb>   # your own firmware
pmbootstrap --aports "$PWD/../../.." init       # device: xiaomi-dipper, systemd
pmbootstrap install && pmbootstrap flasher flash_rootfs && pmbootstrap flasher flash_kernel
```

Full steps: [install](../docs/dipper/install.md). Never use Xiaomi's `flash_all_lock.sh`: it relocks the bootloader.

## Documentation

- [Install and flash](../docs/dipper/install.md)
- [Firmware](../docs/dipper/firmware.md): what is needed and how to get it from your phone
- [Kernel patches and credits](../docs/dipper/kernel.md)
- [Stability on long uptime](../docs/dipper/stability.md)
- [Hardware quirks](../docs/dipper/quirks.md)
- [Updating to a newer Nura](../docs/dipper/updating.md)
- Branch `nura-dipper-console`: [screen console](../docs/dipper/console.md), [server helpers](../docs/dipper/tools.md)

## Licence

Packaging and scripts: MIT, like pmaports. Kernel patches: GPL-2.0, like the kernel files they change;
their authors are listed in [kernel.md](../docs/dipper/kernel.md). No firmware is included.
