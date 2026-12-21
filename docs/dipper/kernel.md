# Kernel patches and credits

Package: `device/community/linux-postmarketos-qcom-sdm845` (Nura's SDM845 kernel, here moved to sdm845-mainline
`sdm845-7.3.7-r0`, a stable 7.3 release; Nura itself is on 7.1-rc1).
The patches change Linux kernel files and are GPL-2.0 like those files.

| Patch | What it does | Origin |
|---|---|---|
| `sdm845-nt36672a-devm-panel-add.patch` | Build fix for the Poco F1 panel driver in the `sdm845-7.3.7-r0` tag (`devm_drm_panel_add()` takes the device too) | this repository |
| `ath10k-wcn3990-vht.patch` | Advertise 802.11ac (VHT) rates on WCN3990; without it 5 GHz stays at 802.11n | [pmos-polaris-fixes](https://github.com/2114460639/pmos-polaris-fixes) `polaris-wifi-vht.patch` |
| `mac80211-sta-destroy-nowarn.patch` | Silence a harmless warning on Wi-Fi disconnect | [debian-polaris](https://github.com/2114460639/debian-polaris) `polaris-sta-destroy-nowarn.patch` |
| `fbcon-scrollback.patch` | Scrollback on the text console | [debian-dipper](https://github.com/2114460639/debian-dipper) |
| `dipper.patch` | Mi 8 device tree | debian-dipper; imports David Heidelberg's "[PATCH v2 0/2] Introduce support for Xiaomi Mi 8", with fixes. Here: `tz_mem` reservation restored (the hang fix, see [stability.md](stability.md)); vibration motor enabled (PMI8998 haptics, LRA settings as on the Poco F1); `vbus-supply` on the USB-C connector (OTG); Bluetooth uses the generic `qca/crnv21.bin` (see below) |
| `dipper-stmfts5-scan-mode.patch` | Touch controller (ST FTS5) starts scanning reliably after a cold boot | debian-dipper |
| `dipper-panel.patch` | Samsung EA8074 panel driver (on 7.3 with `devm_drm_panel_alloc()`) | debian-dipper |
| `dipper-panel-top-margin.patch` | `panel_samsung_ea8074.top_margin=<rows>`: picture starts below the notch | this repository |
| `dipper-msm-fbdev-defio.patch` | `/dev/fb0` writes reach the command-mode panel (framebuffer apps such as buffyboard) | this repository |

Upstream in 7.3, so no longer patched here: PMI8998 USB-C / VBUS / Power Delivery (the 7.1 tree used
debian-polaris `polaris-usb-*.patch`), and Nura's `libbpf-Fix-UAF` / `enable-dynamic-ftrace` patches.
The 7.3 haptics driver is new: its input device is `pmi8998_haptics` (7.1: `spmi_haptics`) and the rumble
strength is linear, so `nura-dipper-console` r2+ handles both.

Bluetooth: the WCN3990 rejects the stock Xiaomi NVM (`qca/Xiaomi/dipper/crnv21.bin`, "QCA TLV with error
stat 0x0 rtype 0x4 (0x5)") with the current `crbtfw21.tlv`. Its in-band sleep setting is then never applied,
the controller never answers the wake byte and every HCI command times out (hci0 stays down). The device tree
therefore has no `firmware-name`, like the Poco F1, and loads the generic NVM from linux-firmware.

Kernel config changes against Nura: EA8074 panel built in, `FONT_TER16x32` for the console, bigger fbdev
buffer (`DRM_FBDEV_OVERALLOC=300`), netconsole, soft/hard lockup and hung task detectors, no ath10k debug.
7.3: `HW_RANDOM_QCOM` and `INPUT_QCOM_PMI8998_HAPTICS` as modules; the Qualcomm crypto engine stays
off (marked broken upstream).

Thanks to the author of debian-dipper / debian-polaris / pmos-polaris-fixes (GitHub 2114460639), David Heidelberg,
and [Mechres/xiaomi-mi8-dipper](https://github.com/Mechres/xiaomi-mi8-dipper), whose device packaging this follows.

Patches from Nura's tree for the Mi Mix 2S (polaris) that do not affect the Mi 8 (its own device tree, panel,
audio, camera) are not included.
