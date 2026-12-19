# Stability on long uptime

Collected on one Mi 8 running 24/7 as a home server, December 2026.

## 1. Hard hangs and RCU-stall panics: fixed (missing `tz_mem`)

Symptom: after hours to days the phone froze, sometimes rebooted. pstore (`ramoops`, archived to
`/var/lib/systemd/pstore/`) showed RCU stalls in `cpuidle_enter` and "failed to stop secondary CPUs".

Root cause: the Mi 8 device tree in debian-dipper's `dipper.patch` deleted the `tz_mem` reserved-memory node
(`/delete-node/ &tz_mem;`) and only reserved 2 MB at `0x88f00000`. Linux therefore used
`0x86200000-0x8aafffff` as normal RAM although TrustZone owns it (stock MIUI: `removed_region` no-map;
Poco F1 upstream: `tz_mem` at `0x86200000`, size `0x4900000`). When the kernel put data there, it was corrupted.

Fix (in `dipper.patch` here): `tz-mem@86200000` with `reg = <0 0x86200000 0 0x4900000>` and `no-map`.
Check on the phone: `/proc/iomem` has no "System RAM" in `86200000-8aafffff`. Stress tests after the fix ran clean.

## 2. Mitigations still shipped in `device-xiaomi-dipper`

Added before the root cause was found; kept for now, to be removed once uptime without them is proven:

- `/usr/lib/tmpfiles.d/90-dipper-no-cluster-collapse.conf`: deep idle (`state1`, per-CPU power collapse) off
  on all CPUs, WFI stays. Costs some idle power. Delete the file and reboot to test without it.
- `/etc/sysctl.d/90-dipper-crash.conf`: panic on RCU stall, oops, soft and hard lockup; restart after 10 s,
  so a hang becomes a reboot instead of a frozen phone.

## 3. Wi-Fi firmware stalls under traffic

`ath10k_snoc ... failed to install key ... -110`, then the connection is lost and re-authentication times out.
Power save is a known trigger on WCN3990: NetworkManager `wifi.powersave = 2`
(`/etc/NetworkManager/conf.d/30-wifi-powersave-off.conf`).

## 4. Charging on weak USB ports

Do not raise `pmi8998-charger` `current_max` above what AICL settled on in a tight loop: on a weak PC port
the charger lowers it again and again (seen 1,727 times in 33 h with a Debian script).

## Debugging tools in this kernel

- pstore/ramoops: look in `/var/lib/systemd/pstore/` after any unexpected reboot.
- netconsole (module): `modprobe netconsole netconsole=6666@172.16.42.1/usb0,6666@172.16.42.2/<pc-mac>`,
  on the PC `nc -klu 6666`.
- Soft/hard lockup and hung task detectors.
