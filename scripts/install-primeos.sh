#!/system/bin/sh
set -eu

KREL='4.9.194-primeos+'
HERE="$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)"
MODDIR="/system/lib/modules/$KREL"
FW_DIR="/system/etc/firmware"

if [ "$(id -u)" != "0" ]; then
  echo "Open Terminal, run su, then run this installer again."
  exit 1
fi
if [ "$(uname -r)" != "$KREL" ]; then
  echo "Wrong kernel: running $(uname -r), package is for $KREL. Nothing installed."
  exit 1
fi

mount -o rw,remount /system 2>/dev/null || true
mkdir -p "$MODDIR" "$FW_DIR"
cp "$HERE/system/lib/modules/$KREL/aic_load_fw.ko" "$MODDIR/"
cp "$HERE/system/lib/modules/$KREL/aic8800_fdrv.ko" "$MODDIR/"
cp "$HERE/system/etc/firmware/"* "$FW_DIR/"
chmod 0644 "$MODDIR"/*.ko "$FW_DIR"/*
chmod 0755 "$HERE/aic-eject"
sync

# Load the existing cfg80211 dependency if PrimeOS has not loaded it already.
if ! grep -q '^cfg80211 ' /proc/modules 2>/dev/null; then
  if command -v modprobe >/dev/null 2>&1; then
    modprobe cfg80211 || true
  elif [ -f "$MODDIR/cfg80211.ko" ]; then
    insmod "$MODDIR/cfg80211.ko" || true
  fi
fi

# Load AIC's boot/firmware helper before the Wi-Fi function driver.
insmod "$MODDIR/aic_load_fw.ko" 2>/dev/null || true
insmod "$MODDIR/aic8800_fdrv.ko"
sync

echo "Driver files installed and modules loaded."
echo "Now eject the AIC virtual driver disk to switch a69c:5721 into Wi-Fi mode:"
"$HERE/aic-eject"
echo "Wait 5-10 seconds, then check PrimeOS Wi-Fi settings."
