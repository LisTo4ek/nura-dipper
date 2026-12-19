# Install Nura on the Xiaomi Mi 8

Needs: an unlocked bootloader, `fastboot` and `adb` on the PC, [pmbootstrap](https://gitlab.nura.eco/nura/pmbootstrap)
and this repository. **Installing erases the userdata partition** (everything on the phone).

1. Clone this repository (branch `nura-dipper`, or `nura-dipper-console` for the screen console).
2. Make your firmware tarball, see [firmware.md](firmware.md):
   `device/testing/firmware-xiaomi-dipper/make-firmware-tarball.sh <root|adb>`
3. `pmbootstrap --aports /path/to/this/repo init`
   - device `xiaomi-dipper` (vendor xiaomi), systemd, a user interface of your choice
     (`console` or `buffyboard` for a server; the screen console comes as a package, see below).
4. `pmbootstrap install` (asks for the user password).
5. Phone in fastboot mode (Volume Down + Power), USB cable in:
   ```sh
   fastboot erase userdata               # this bootloader does not write zeroed blocks
   pmbootstrap flasher flash_rootfs
   pmbootstrap flasher flash_kernel
   fastboot reboot
   ```
   To try a build without flashing: `pmbootstrap flasher boot` (boots from RAM once).
6. SSH over the cable: `ssh user@172.16.42.1`.

Screen console (branch `nura-dipper-console`): add `nura-dipper-console nura-dipper-tools` to
`pmbootstrap install --add`, or `sudo apk add` them later. See [console.md](console.md) on that branch.

## Do not

- Do not run Xiaomi's `flash_all_lock.sh`: it relocks the bootloader with an unsigned system on it.
- Do not `apk upgrade` blindly: a newer Nura kernel without these patches does not boot the Mi 8 correctly.
  Rebuild from this repository instead ([updating.md](updating.md)).
