# Kernel patches and credits

Package: `device/community/linux-postmarketos-qcom-sdm845` (Nura's SDM845 kernel, sdm845-mainline 7.1-rc1).
The patches change Linux kernel files and are GPL-2.0 like those files.

| Patch | What it does | Origin |
|---|---|---|
| `libbpf-Fix-UAF-in-strset__add_str.patch`, `enable-dynamic-ftrace.patch` | Nura's own | Nura pmaports |
| `sdm845-pmi8998-usb-vbus.patch` | VBUS regulator of the PMI8998 | [debian-polaris](https://github.com/2114460639/debian-polaris) `polaris-usb-vbus.patch`, Mi Mix 2S parts removed |
| `sdm845-pmi8998-usb-typec.patch` | Type-C port driver for the PMI8998 | debian-polaris `polaris-usb-typec.patch`, Mi Mix 2S parts removed |
| `sdm845-pmi8998-usb-pd.patch` | USB Power Delivery on that port | debian-polaris `polaris-usb-pd.patch`, Mi Mix 2S parts removed |
| `ath10k-wcn3990-vht.patch` | Advertise 802.11ac (VHT) rates on WCN3990; without it 5 GHz stays at 802.11n | [pmos-polaris-fixes](https://github.com/2114460639/pmos-polaris-fixes) `polaris-wifi-vht.patch` |
| `mac80211-sta-destroy-nowarn.patch` | Silence a harmless warning on Wi-Fi disconnect | debian-polaris `polaris-sta-destroy-nowarn.patch` |
| `fbcon-scrollback.patch` | Scrollback on the text console | [debian-dipper](https://github.com/2114460639/debian-dipper) |
| `dipper.patch` | Mi 8 device tree | debian-dipper; imports David Heidelberg's "[PATCH v2 0/2] Introduce support for Xiaomi Mi 8", with fixes. Here: `tz_mem` reservation restored (the hang fix, see [stability.md](stability.md)), vibration motor enabled (PMI8998 haptics, settings as on the Poco F1) |
| `dipper-stmfts5-scan-mode.patch` | Touch controller (ST FTS5) starts scanning reliably after a cold boot | debian-dipper |
| `dipper-panel.patch` | Samsung EA8074 panel driver | debian-dipper |
| `dipper-panel-top-margin.patch` | `panel_samsung_ea8074.top_margin=<rows>`: picture starts below the notch | this repository |
| `dipper-msm-fbdev-defio.patch` | `/dev/fb0` writes reach the command-mode panel (framebuffer apps such as buffyboard) | this repository |

Kernel config changes against Nura: EA8074 panel built in, `FONT_TER16x32` for the console, bigger fbdev
buffer (`DRM_FBDEV_OVERALLOC=300`), netconsole, soft/hard lockup and hung task detectors, no ath10k debug.

Thanks to the author of debian-dipper / debian-polaris / pmos-polaris-fixes (GitHub 2114460639), David Heidelberg,
and [Mechres/xiaomi-mi8-dipper](https://github.com/Mechres/xiaomi-mi8-dipper), whose device packaging this follows.

Patches from Nura's tree for the Mi Mix 2S (polaris) that do not affect the Mi 8 (its own device tree, panel,
audio, camera) are not included.
