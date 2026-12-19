#!/bin/sh
# Pack the Mi 8 firmware this package needs into firmware-xiaomi-dipper.tar.gz (next to this script).
# The files are proprietary and differ per phone (Wi-Fi board data, modem): take them from YOUR phone.
#   ./make-firmware-tarball.sh ROOT     ROOT holds lib/firmware/... or usr/lib/firmware/... , for example
#                                       a mounted Debian/postmarketOS root that already runs on the phone
#   ./make-firmware-tarball.sh adb      the same, read over adb from a running Linux on the phone (root)
# The list of files is firmware.list. See docs/dipper/firmware.md for where they come from on Android.
set -eu
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=$HERE/firmware-xiaomi-dipper.tar.gz
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
src=${1:?use: $0 ROOT|adb}
missing=0
while read -r f; do
	rel=${f#usr/}                       # usr/lib/firmware/x -> lib/firmware/x
	mkdir -p "$TMP/$(dirname "$f")"
	if [ "$src" = adb ]; then
		adb exec-out "cat /usr/$rel 2>/dev/null || cat /$rel" > "$TMP/$f" 2>/dev/null || true
	elif [ -f "$src/$f" ]; then cp "$src/$f" "$TMP/$f"
	elif [ -f "$src/$rel" ]; then cp "$src/$rel" "$TMP/$f"
	fi
	if [ ! -s "$TMP/$f" ]; then echo "missing: $f" >&2; missing=$((missing + 1)); rm -f "$TMP/$f"; fi
done < "$HERE/firmware.list"
[ "$missing" = 0 ] || { echo "$missing files missing, nothing written" >&2; exit 1; }
tar --owner=0 --group=0 --numeric-owner -C "$TMP" -czf "$OUT" usr
echo "written: $OUT"
