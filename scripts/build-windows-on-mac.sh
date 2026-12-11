#!/usr/bin/env bash
# Cross-builds the Windows x64 plugin DLL (and the Windows test programs) on macOS:
# clang-cl + lld from Homebrew, with the Windows SDK / CRT from xwin. The result runs only on Windows
# (copy the DLL to the test PC). The portable offline tests run natively: tools/run_tests.sh.
#
# Usage:
#   scripts/build-windows-on-mac.sh            DLL only          -> build/mac-windows-x64/ets2_truck_dirt.dll
#   scripts/build-windows-on-mac.sh --tests    DLL + probetest.exe + rain_upload_test.exe
# The shared menu (the Mod Hub's Shift+F12 tab) is always embedded, from SHARED_MOD_UI_DIR (default: the sibling
# "../Brake Fade" checkout); the build fails without it. NO_SHARED_MOD_UI=1 builds without it, into
# build/mac-windows-x64-no-mod-hub, which the copy to the test PC and make_release.sh refuse (tools/check_mod_hub_menu.sh).
#
# One-time setup: see docs/DESENVOLVIMENTO-NO-MAC.md (brew install llvm lld xwin cmake; xwin splat).
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
root=$PWD

want_tests=0
[ "${1:-}" = "--tests" ] && want_tests=1

export PATH="$(brew --prefix llvm)/bin:$(brew --prefix lld)/bin:$PATH"

# Windows SDK + CRT (xwin splat). Own copy, else the sibling Brake Fade checkout's (same layout, ~630 MB).
sdk="${DIRT_WINSDK:-build/windows-sdk}"
if [[ ! -d "$sdk/sdk/include/um" || ! -d "$sdk/crt/lib/x64" ]]; then
    sdk="../Brake Fade/build/windows-sdk"
fi
if [[ ! -d "$sdk/sdk/include/um" || ! -d "$sdk/crt/lib/x64" ]]; then
    echo "Windows SDK missing. See docs/DESENVOLVIMENTO-NO-MAC.md." >&2
    exit 1
fi
if [ ! -f third_party/scs_sdk/include/scssdk.h ]; then
    echo "SCS SDK headers missing (third_party/scs_sdk/include/scssdk.h); restore them from git." >&2
    exit 1
fi

out=build/mac-windows-x64
if [ "${NO_SHARED_MOD_UI:-0}" = 1 ]; then
    unset SHARED_MOD_UI_DIR
    out+=-no-mod-hub
else
    SHARED_MOD_UI_DIR="${SHARED_MOD_UI_DIR:-../Brake Fade}"
    if [ ! -f "$SHARED_MOD_UI_DIR/src/shared_host.cpp" ]; then
        echo "Shared menu missing: $SHARED_MOD_UI_DIR/src/shared_host.cpp (set SHARED_MOD_UI_DIR to the Brake Fade checkout)." >&2
        exit 1
    fi
fi
gen=$out/generated
ver=$out/version
mkdir -p "$out" "$gen" "$ver" "$out/obj"

# Version from git and the embedded texts, with the same cmake scripts as the MSVC build.
base=$(sed -n 's/^[[:space:]]*set(DIRT_VERSION_BASE "\(.*\)")/\1/p' CMakeLists.txt)
cmake -DBASE="$base" -DSRC="$root" -DHEADER="$root/$ver/dirt_version.h" -DTEXT="$root/$out/version.txt" \
      -P tools/release/version.cmake
cmake -DLANG_DIR="$root/lang" -DOUT="$root/$gen/lang_texts.inc" -P tools/embed_lang.cmake

winsdk=(-imsvc "$sdk/crt/include" -imsvc "$sdk/sdk/include/ucrt" -imsvc "$sdk/sdk/include/shared"
        -imsvc "$sdk/sdk/include/um" -imsvc "$sdk/sdk/include/winrt")
libpaths=("/libpath:$sdk/crt/lib/x64" "/libpath:$sdk/sdk/lib/um/x64" "/libpath:$sdk/sdk/lib/ucrt/x64")
# __FILE__ (asserts in ImGui) must not carry this Mac's folders into the DLL: paths are kept from the projects'
# parent folder down (e.g. "Brake Fade/third_party/imgui/imgui.cpp").
common=(--target=x86_64-pc-windows-msvc -fuse-ld=lld -msse4.1 /nologo /utf-8 /MT /O2 /W3
        "/clang:-ffile-prefix-map=$(dirname "$root")/=" "/clang:-ffile-prefix-map=$HOME/="
        /DWIN32_LEAN_AND_MEAN /DNOMINMAX /D_CRT_SECURE_NO_WARNINGS "${winsdk[@]}")
cxx=("${common[@]}" /std:c++17 /EHsc)

minhook=(third_party/minhook/src/buffer.c third_party/minhook/src/hook.c
         third_party/minhook/src/trampoline.c third_party/minhook/src/hde/hde64.c)
sources=(src/plugin.cpp src/gpu_probe.cpp src/tint.cpp src/rig_tracker.cpp src/dirt_model.cpp src/dirt_state.cpp
         src/test_panel.cpp src/panel_draw.cpp src/compat.cpp src/pattern.cpp src/trigger_probe.cpp src/wiper.cpp
         src/wash.cpp src/overlay.cpp src/lang.cpp src/lang_embed.cpp src/payment.cpp src/station.cpp
         src/input_hook.cpp src/menu.cpp src/premap.cpp src/cargo_dirt.cpp)
syslibs=(kernel32.lib user32.lib gdi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib advapi32.lib)

ui_resources=()
if [[ -n "${SHARED_MOD_UI_DIR:-}" ]]; then
    ui="$(cd "$SHARED_MOD_UI_DIR" && pwd)"
    imgui="$ui/third_party/imgui"
    cxx+=(/DDIRT_SHARED_MOD_UI /DUNICODE /D_UNICODE /I "$ui/src" /I "$imgui")
    for source in "$ui/src/"{shared_ui,shared_host,menu_draw,panel_surface,notice_draw,localization,i18n,hub_catalog,hub_state}.cpp \
        "$imgui/"{imgui,imgui_draw,imgui_tables,imgui_widgets}.cpp "$imgui/backends/imgui_impl_dx11.cpp"; do
        sources+=("/Tp$source")
    done
    (cd "$ui" && llvm-rc /fo "$root/$out/shared-mod-ui.res" src/resources.rc)
    python3 "$ui/tools/check_translations.py" src/plugin.cpp  # every menu text in all shared catalogs
    ui_resources=("$out/shared-mod-ui.res")
    syslibs+=(d3d11.lib dxgi.lib d3dcompiler.lib dinput8.lib dxguid.lib)
fi

# MinHook (C) as objects; clang-cl compiles .c as C.
for f in "${minhook[@]}"; do
    clang-cl "${common[@]}" /I third_party/minhook/include /c "$f" "/Fo$out/obj/$(basename "$f" .c).obj"
done
minhook_objs=("$out"/obj/buffer.obj "$out"/obj/hook.obj "$out"/obj/trampoline.obj "$out"/obj/hde64.obj)

echo "== DLL"
clang-cl "${cxx[@]}" /I third_party/scs_sdk/include /I src /I "$ver" /I "$gen" /I third_party/minhook/include \
    /LD "${sources[@]}" "${minhook_objs[@]}" ${ui_resources[@]+"${ui_resources[@]}"} "/Fo$out/obj/" "/Fe$out/ets2_truck_dirt.dll" \
    /link /machine:x64 /def:src/exports.def "/implib:$out/ets2_truck_dirt.lib" "${libpaths[@]}" "${syslibs[@]}"

if [ "$want_tests" = 1 ]; then
    echo "== probetest, rain_upload_test"
    clang-cl "${cxx[@]}" /I third_party/scs_sdk/include /I third_party/minhook/include /I src \
        tools/probetest/probetest.cpp "${minhook_objs[@]}" "/Fo$out/obj/" "/Fe$out/probetest.exe" \
        /link /machine:x64 "${libpaths[@]}" "${syslibs[@]}" d3d11.lib d3dcompiler.lib
    clang-cl "${cxx[@]}" /I src tools/rain_upload_test.cpp "/Fo$out/obj/" \
        "/Fe$out/rain_upload_test.exe" /link /machine:x64 "${libpaths[@]}" "${syslibs[@]}" d3d11.lib
fi

cp dist/ets2_truck_dirt.ini "$out/ets2_truck_dirt.ini"
echo "== done"
ls -l "$out/ets2_truck_dirt.dll"
if [ "$want_tests" = 1 ]; then
    ls -l "$out/probetest.exe" "$out/rain_upload_test.exe"
fi
shasum -a 256 "$out/ets2_truck_dirt.dll"
if [[ -n "${SHARED_MOD_UI_DIR:-}" ]]; then tools/check_mod_hub_menu.sh "$out/ets2_truck_dirt.dll"; fi
