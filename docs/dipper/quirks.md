# Hardware quirks

Things that behave unexpectedly on this phone with this kernel. Workarounds that are only needed by the
optional screen console live on the `nura-dipper-console` branch.

- **Notch**: the panel driver option `panel_samsung_ea8074.top_margin=90` (kernel command line in
  `deviceinfo`) starts the picture below the notch. The screen is reported as 1080x2158.
- **Backlight after a screen power cycle**: the EA8074 driver leaves `bl_power` at 4 (off) and then rejects
  brightness writes with `EINVAL`. Write `0` to `/sys/class/backlight/*/bl_power` before the brightness.
- **USB unplug is not noticed**: after pulling the cable the gadget stays "configured", `usb0` keeps its carrier
  and `tcpm-source-psy-*` stays online. Only the PC no longer answering shows it.
- **Charging from a PC port** can stop after a replug (charger `online=0` although plugged in). A wall charger
  or replugging helps; a different cable sometimes does.
- **Wi-Fi MAC**: ath10k finds no valid address and picks a random one at every start. `dipper-wifi-address`
  sets the one `bootmac` derives from the serial number (turn off: `touch /etc/dipper-features/wifi-address.off`).
- **userdata**: the bootloader does not write zeroed blocks; run `fastboot erase userdata` before flashing.
