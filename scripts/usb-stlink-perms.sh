#!/usr/bin/env bash
# Fix ST-Link (0483:3748) USB permissions in devcontainer / WSL usbipd.
set -euo pipefail

fix_node() {
    local node="$1"
    if [[ -c "$node" ]]; then
        chmod 666 "$node" 2>/dev/null || sudo chmod 666 "$node"
        echo "ST-Link: $node -> $(ls -la "$node")"
    fi
}

while read -r bus dev _; do
    [[ "$bus" =~ ^[0-9]+$ ]] || continue
    [[ "$dev" =~ ^[0-9]+$ ]] || continue
    fix_node "/dev/bus/usb/$(printf '%03d' "$bus")/$(printf '%03d' "$dev")"
done < <(lsusb -d 0483:3748 2>/dev/null | sed -n 's/.*Bus \([0-9]*\) Device \([0-9]*\).*/\1 \2/p')
