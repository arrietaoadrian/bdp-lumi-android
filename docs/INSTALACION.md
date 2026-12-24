# Instalación y actualización

## 1. Requisitos

- Android 10 o superior (el APK tiene `targetSdk 29`; el helper usa APIs de `VibratorManager`/`LightsManager` y HID Host).
- Mando **DualShock 4** emparejado por **Bluetooth** al teléfono (no por USB al PC).
- Datos base del juego ya presentes en `/sdcard/Android/data/com.bpdpkg/files/` (los crea la instalación original al arrancar por primera vez).
- Para Android 12+: permiso `BLUETOOTH_CONNECT` concedido a `com.bpdpkg`.

## 2. Instalar el APK final

El APK final está adjunto en GitHub Releases (`bpdpkg1.1_final_bt.apk`).

```bash
adb install -r bpdpkg1.1_final_bt.apk
adb shell pm grant com.bpdpkg android.permission.BLUETOOTH_CONNECT
```

La firma es la misma que la del APK original modificado (certificado debug, SHA-256 `8e5cc639ddda24fc494e35d5992c5a5ba042b34de2407feb5ee9c66425b3651a`), así que `install -r` conserva datos y partida.

> ⚠️ **No desinstales la app ni pulses "Borrar datos"** en Ajustes > Apps > Pokémon BD: se borraría `/sdcard/Android/data/com.bpdpkg/`, que contiene los assets parcheados **y la partida guardada**.
>
> En algunos teléfonos `am force-stop` o reiniciar no borra nada; solo desinstalar / borrar datos / borrar la carpeta manualmente.

## 3. Aplicar los datos parcheados

Con el juego cerrado (`adb shell am force-stop com.bpdpkg`), desde la raíz del repo:

```bash
bash patch/tools/apply_data.sh
```

O manualmente:

```bash
FILES=/sdcard/Android/data/com.bpdpkg/files
adb push patch/data/BpdPkg_mod.bin "$FILES/AssetAssistant/BpdPkg.bin"
adb push patch/data/merged_shaders  "$FILES/AssetAssistant/Dpr/shaders"
adb push patch/data/ev_script       "$FILES/AssetAssistant/Dpr/ev_script"
adb push patch/data/gamesettings    "$FILES/AssetAssistant/Dpr/scriptableobjects/gamesettings"
adb push patch/data/merged_ui/sharedui           "$FILES/AssetAssistant/UIs/shareduiassets/sharedui"
adb push patch/data/merged_ui/uiresidentwindow   "$FILES/AssetAssistant/UIs/ui/uiresidentwindow"
adb push patch/data/merged_ui/tips               "$FILES/AssetAssistant/UIs/textures/field/tips"
adb push patch/data/merged_ui/pokemon            "$FILES/AssetAssistant/UIs/textures/pokemon"
adb push patch/data/merged_ui/zukan              "$FILES/AssetAssistant/UIs/textures/zukan"
adb shell 'chmod 644 /sdcard/Android/data/com.bpdpkg/files/AssetAssistant/BpdPkg.bin /sdcard/Android/data/com.bpdpkg/files/AssetAssistant/Dpr/shaders /sdcard/Android/data/com.bpdpkg/files/AssetAssistant/Dpr/ev_script /sdcard/Android/data/com.bpdpkg/files/AssetAssistant/Dpr/scriptableobjects/gamesettings /sdcard/Android/data/com.bpdpkg/files/AssetAssistant/UIs/shareduiassets/sharedui /sdcard/Android/data/com.bpdpkg/files/AssetAssistant/UIs/ui/uiresidentwindow /sdcard/Android/data/com.bpdpkg/files/AssetAssistant/UIs/textures/field/tips /sdcard/Android/data/com.bpdpkg/files/AssetAssistant/UIs/textures/pokemon /sdcard/Android/data/com.bpdpkg/files/AssetAssistant/UIs/textures/zukan'
```

Detalles importantes:

- `AssetAssistant/BpdPkg.bin` **debe** ser `BpdPkg_mod.bin` (10 919 912 bytes); el original provoca `FileNotFound`.
- `AssetAssistant/Dpr/shaders` **debe** ser el bundle híbrido `merged_shaders` (md5 `3dea553d1c71c7cfabe989f5543a2435`).
- `AssetAssistant/Dpr/ev_script` **debe** ser `patch/data/ev_script` (md5 `8ce3e3fd66b96388e9ec18b5aae0cfc3`): sin este parche la enfermera del Centro Pokémon muestra el aviso de "instalación del mod" y el diálogo se queda bloqueado.
- `AssetAssistant/Dpr/scriptableobjects/gamesettings` **debe** ser `patch/data/gamesettings` (md5 `ce0345bce2e13c2fdd44db66fe474317`): con el `gamesettings` original del mod se activan las nieblas (velos azul/blanco/amarillo) de las arenas de combate en Android.
- Los cinco bundles de `merged_ui/` deben tener target platform 13 (Android); si se regeneran mal, fallan con "build target 38".

## 4. Hacer copia de seguridad de la partida

La partida está en:

```
/sdcard/Android/data/com.bpdpkg/files/nn/save/0100000011D90000/00000000000000010000000000000000
```

Copia recomendada (con el juego cerrado):

```bash
adb pull /sdcard/Android/data/com.bpdpkg/files/nn/save ./save-backup
```

## 5. Arranque

- El flujo de título es sensible al timing: esperar el vídeo/logo y "PULSA EL BOTÓN A"; en el mando real: A y luego A para iniciar.
- Si la pantalla de carga no avanza en ~10 s, cerrar el juego (`am force-stop com.bpdpkg`) y reabrirlo.
- Con el mando DS4 conectado antes de abrir el juego, al iniciar se oye/ve un pulso corto de confirmación HID y el LED pasa a cian.
- Controles táctiles/ADB de referencia usados en pruebas: A `(2245, 902)`, B/atrás `(2150, 1040)`, X `(2092, 787)`, joystick izquierdo centrado en `(410, 735)`.
