# Firmware

The Mi 8 needs Qualcomm/Xiaomi firmware that is signed for the phone and may not be redistributed, and part of
it (Wi-Fi board data, Bluetooth calibration) belongs to the individual phone. This repository has only the
**recipe** (`device/testing/firmware-xiaomi-dipper/`); you supply the files from your own Mi 8.

The package builds from `firmware-xiaomi-dipper.tar.gz` in that folder (ignored by git). Create it with:

```sh
cd device/testing/firmware-xiaomi-dipper
./make-firmware-tarball.sh adb        # from a Mi 8 running Linux (Debian, postmarketOS, Nura), adb as root
./make-firmware-tarball.sh /mnt/root  # from a folder holding lib/firmware/... or usr/lib/firmware/...
```

It collects exactly the files in `firmware.list` and stops if one is missing.

## Files

| File (under `/usr/lib/firmware/`) | Used by |
|---|---|
| `qcom/sdm845/Xiaomi/dipper/a630_zap.mbn` | GPU (Adreno 630), also copied into the initramfs |
| `qcom/sdm845/Xiaomi/dipper/adsp.mbn` (+ `adspr.jsn`, `adspua.jsn`) | audio DSP |
| `qcom/sdm845/Xiaomi/dipper/mba.mbn`, `modem.mbn` (+ `modemr.jsn`, `modemuw.jsn`) | modem, **also needed for Wi-Fi** |
| `qcom/sdm845/Xiaomi/dipper/wlanmdsp.mbn` | Wi-Fi firmware (runs on the modem) |
| `qcom/sdm845/Xiaomi/dipper/ipa_fws.mbn` | IPA (mobile data) |
| `qcom/sdm845/Xiaomi/dipper/cdsp.mbn`, `slpi.mbn`, `venus.mbn` (+ `.jsn`) | compute DSP, sensors, video |
| `ath10k/WCN3990/hw1.0/board-2.bin`, `firmware-5.bin`, `wlanmdsp.mbn` | Wi-Fi board data |
| `qca/Xiaomi/dipper/crnv21.bin` | Bluetooth calibration (NVM); not used since kernel 7.3.7, see [kernel.md](kernel.md) |
| `tas2557_uCDSP.bin` | speaker amplifier |

GPU `a630_gmu.bin` / `a630_sqe.fw` and the QCA Bluetooth firmware come from Nura's `linux-firmware-*` packages.

## From the stock MIUI fastboot ROM (`dipper_global_images_*.tgz`)

If no Linux runs on the phone yet:

```sh
tar xzf dipper_global_images_*.tgz
simg2img images/vendor.img vendor.raw                    # if sparse
debugfs -R "dump /firmware/a630_zap.elf a630_zap.mbn" vendor.raw
debugfs -R "dump /firmware/tas2557_uCDSP_aac.bin tas2557_uCDSP.bin" vendor.raw
mcopy -i images/modem.img ::/image/* modem-image/        # FAT: adsp.*, modem.*, mba.mbn, wlanmdsp.mbn, ...
python3 pil-squash.py modem-image/adsp.mdt adsp.mbn      # merge split .mdt/.bNN (Mechres tools/pil-squash.py)
python3 pil-squash.py modem-image/modem.mdt modem.mbn
```

Put the files in the layout above under `<dir>/usr/lib/firmware/` and run `./make-firmware-tarball.sh <dir>`.
The Wi-Fi `board-2.bin` is built from the stock `bdwlan.bin` with `ath10k-bdencoder`
(see [Mechres/xiaomi-mi8-dipper](https://github.com/Mechres/xiaomi-mi8-dipper) `docs/WIFI.md`).
This path is documented but was not re-tested here; the `adb` path was (identical files).
