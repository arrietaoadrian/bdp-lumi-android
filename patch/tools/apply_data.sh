#!/system/bin/sh
# Copia los datos parcheados del repo al teléfono (vía adb desde Termux/PC).
# Uso: bash patch/tools/apply_data.sh [serial_adb]
set -e
SERIAL="${1:-}"
ADB="adb"
[ -n "$SERIAL" ] && ADB="adb -s $SERIAL"
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
FILES=/sdcard/Android/data/com.bpdpkg/files

$ADB shell am force-stop com.bpdpkg || true
$ADB push "$ROOT/patch/data/BpdPkg_mod.bin" "$FILES/AssetAssistant/BpdPkg.bin"
$ADB push "$ROOT/patch/data/merged_shaders" "$FILES/AssetAssistant/Dpr/shaders"
$ADB push "$ROOT/patch/data/ev_script" "$FILES/AssetAssistant/Dpr/ev_script"
$ADB push "$ROOT/patch/data/gamesettings" "$FILES/AssetAssistant/Dpr/scriptableobjects/gamesettings"
$ADB push "$ROOT/patch/data/merged_ui/sharedui" "$FILES/AssetAssistant/UIs/shareduiassets/sharedui"
$ADB push "$ROOT/patch/data/merged_ui/uiresidentwindow" "$FILES/AssetAssistant/UIs/ui/uiresidentwindow"
$ADB push "$ROOT/patch/data/merged_ui/tips" "$FILES/AssetAssistant/UIs/textures/field/tips"
$ADB push "$ROOT/patch/data/merged_ui/pokemon" "$FILES/AssetAssistant/UIs/textures/pokemon"
$ADB push "$ROOT/patch/data/merged_ui/zukan" "$FILES/AssetAssistant/UIs/textures/zukan"
$ADB shell "chmod 644 $FILES/AssetAssistant/BpdPkg.bin $FILES/AssetAssistant/Dpr/shaders $FILES/AssetAssistant/Dpr/ev_script $FILES/AssetAssistant/Dpr/scriptableobjects/gamesettings $FILES/AssetAssistant/UIs/shareduiassets/sharedui $FILES/AssetAssistant/UIs/ui/uiresidentwindow $FILES/AssetAssistant/UIs/textures/field/tips $FILES/AssetAssistant/UIs/textures/pokemon $FILES/AssetAssistant/UIs/textures/zukan"
echo "Datos parcheados aplicados. Empareja el mando y abre el juego."
