#!/usr/bin/env bash
# Fails unless the plugin DLL was built with the shared menu (SHARED_MOD_UI_DIR), the one the Mod Hub lists.
# 20/11/2026: a Mac build without it was installed in ATS and Truck Dirt vanished from the Shift+F12 menu.
# The marker is the log line StartSharedMenu writes (src/plugin.cpp), compiled only with DIRT_SHARED_MOD_UI.
#
# Usage: tools/check_mod_hub_menu.sh <ets2_truck_dirt.dll>
set -euo pipefail
dll=${1:?usage: $0 <ets2_truck_dirt.dll>}
[ -f "$dll" ] || { echo "check_mod_hub_menu: $dll not found" >&2; exit 1; }
if ! LC_ALL=C grep -a -q "Mod Hub menu: registered (shared mod UI v2)" "$dll"; then
    echo "check_mod_hub_menu: $dll has NO Mod Hub menu: build it with SHARED_MOD_UI_DIR=<Brake Fade checkout>" >&2
    exit 1
fi
echo "check_mod_hub_menu: ok ($dll carries the Mod Hub menu)"
