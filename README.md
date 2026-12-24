# Pokémon Brilliant Diamond Mobile (Android) — Luminescent Platinum + Latam + DS5

Repositorio con las modificaciones, parches y documentación para dejar funcionando en Android el port móvil de **Pokémon Brilliant Diamond** con:

- **Luminescent Platinum 2.2F BD**
- **Traducción Latam 2.2F-49-rev3**
- **DS5 Replacements** (iconos/botones de PlayStation 5)
- **Tema oscuro de Luminescent** en los menús
- **Vibración real del DualShock 4 por Bluetooth (HID 0x11 + CRC-32)**
- **Light bar del DS4 según la vida del Pokémon activo**
- **Pokébolas de la maleta corregidas** (sin fallo rosa)
- **Centro Pokémon operativo** (la enfermera cura y el diálogo se cierra correctamente)
- **Combate sin velo azul** en la arena inicial (`g001`)

> Este repositorio contiene **solo parches, código propio y utilidades**. No incluye los datos base del juego ni los APKs originales de terceros; el APK final se distribuye como *release* para copia de seguridad personal y requiere que el usuario tenga su propia copia legal del juego base.

---

## Contenido

| Ruta | Descripción |
|---|---|
| `patch/hook_final.c` | Hook C que se inyecta en `libil2cpp.so`: vibración HID, light bar, detección de daño en combate y rumble de Rewired. |
| `patch/hook_evcmd.c` | Hook C para `EvDataManager::RunEvCmd`: implementa los comandos `ev_script` propios de Luminescent que el `libil2cpp.so` Android no trae (opcodes 1237, 1239, 1240, 1241 y 1248). |
| `patch/hook_items.c` | Hook C para `ItemWork::SubItem`: TMs y Everlasting Candy no se consumen al usarlos. |
| `patch/hook_menu.c` | Menú contextual del equipo: Cambiar Movimientos (relearner) y Cambiar Nombre. |
| `patch/hook_incense.c` | Incienso (menú de flores y slots duales GBA en encuentros), Repel Infinito (objeto + atajo de campo) y odds shiny 1/512 (8 tiradas). |
| `patch/hook_final.ld` | Script de enlazado con las direcciones fijas del hook dentro de `libil2cpp.so`. |
| `patch/patch_final.py` | Aplica `hook_final.elf` sobre `libil2cpp.so` → `libil2cpp_final.so`. |
| `patch/ds4src/com/bpdpkg/Ds4Hid.java` | Helper Java embebido en `classes2.dex`: abre el perfil HID Host y construye/envía los reportes DS4 (motores + LED). |
| `patch/ds4jni/ds4send.c` | Puente JNI para llamar a `BluetoothHidHost.sendData`. |
| `patch/classes2.dex`, `patch/libbpdpkgds4.so` | Artefactos ya compilados del helper (se pueden regenerar; ver `docs/PROCESO_TECNICO.md`). |
| `patch/AndroidManifest_bt.xml` | Manifiesto binario final (añade permisos Bluetooth a VIBRATE/LIGHTS/INTERNET/almacenamiento). |
| `patch/repack_bt.py` | Reempaqueta el APK original con manifiesto, librerías, `classes2.dex` y vídeos de apertura. |
| `patch/repack_bdp.py`, `patch/patch_manifest_bdp.py`, `patch/patch_libil2cpp.py` | Scripts de las primeras fases del port (empaquetado y manifiesto base). |
| `patch/fix_meshes.py`, `patch/recompress_unityfs.py`, `patch/make_merged_shaders.py`, `patch/merge_icons.py`, `patch/fix_ui_sprites.py`, `patch/add_obj_entries.py` | Utilidades para reparar mallas, recomprimir bundles UnityFS, fusionar shaders Android/Switch y fusionar iconos DS5 en los bundles UI. |
| `patch/data/` | Archivos de datos parcheados listos para copiar al teléfono (ver más abajo). |
| `instructions/DS4Vibe_instrucciones.txt` | Notas técnicas originales de la vibración HID del DS4 en este mando. |
| `docs/INSTALACION.md` | Instalación paso a paso, actualización y copia de seguridad de la partida. |
| `docs/VIBRACION_Y_LUZ.md` | Cuándo actúa la barra de luz y cuándo vibra, con intensidades y colores. |
| `docs/PROCESO_TECNICO.md` | Detalle técnico de todos los parches, compilación y solución de problemas. |
| **GitHub Releases** | APK final (`bpdpkg1.1_final_bt.apk`, 379 MB) adjunto en la release `v1.0`. |

---

## Descarga e instalación rápida

1. Descarga `bpdpkg1.1_final_bt.apk` desde **Releases**.
2. Instálalo sobre la instalación existente (misma firma debug, SHA-256 `8e5cc639…b3651a`) o instálalo desde cero tras tener los datos base.
3. Concede el permiso de Bluetooth (Android 12+):
   ```bash
   adb shell pm grant com.bpdpkg android.permission.BLUETOOTH_CONNECT
   ```
4. Copia los datos parcheados de `patch/data/` a `/sdcard/Android/data/com.bpdpkg/files/` (ver `docs/INSTALACION.md`).
5. Empareja el mando DS4 por Bluetooth y abre el juego con el mando ya conectado.

---

## Archivos de datos parcheados (`patch/data/`)

| Archivo en el repo | Destino en el teléfono |
|---|---|
| `BpdPkg_mod.bin` | `files/AssetAssistant/BpdPkg.bin` |
| `merged_shaders` | `files/AssetAssistant/Dpr/shaders` |
| `ev_script` | `files/AssetAssistant/Dpr/ev_script` |
| `gamesettings` | `files/AssetAssistant/Dpr/scriptableobjects/gamesettings` |
| `merged_ui/sharedui` | `files/AssetAssistant/UIs/shareduiassets/sharedui` |
| `merged_ui/uiresidentwindow` | `files/AssetAssistant/UIs/ui/uiresidentwindow` |
| `merged_ui/tips` | `files/AssetAssistant/UIs/textures/field/tips` |
| `merged_ui/pokemon` | `files/AssetAssistant/UIs/textures/pokemon` |
| `merged_ui/zukan` | `files/AssetAssistant/UIs/textures/zukan` |
| `overlay_movies/assets/Movie/dia/Opening/*` | ya van integrados dentro del APK final; solo son necesarios si reempaquetas |

Los bundles UI fusionados llevan **target platform 13 (Android)** en el SerializedFile y combinan el aspecto oscuro de Luminescent/Latam con los iconos DS5. `BpdPkg.bin` debe ser siempre `BpdPkg_mod.bin` (10 919 912 bytes).

`ev_script` es el bundle de Luminescent con los dos saltos de comprobación de instalación de la enfermera desactivados (se conservan todos los comandos originales; solo cambian los valores de comparación de `ev_heal_p01`). `gamesettings` es el bundle de Luminescent con `FogEnable = 0` y `Blurry = 0` en todos los tramos horarios de todos los `RenderSettings` (batalla, rutas, ciudades, cuevas, salas, gimnasios, bosque, subterráneo, etc.) (`patch/fix_fog.py`) para eliminar los velos azules/blancos/amarillos del combate en Android. También incluye la redistribución de encuentros salvajes (`patch/encounters.py` + `patch/encounters_plan.json`), que activa las 513 especies válidas en `FieldEncountTable_d` y `FieldEncountTable_p` (md5 actual `33f93c18332ee06dcfd5a1a2ce7a7373`).

> Los datos base (~5,9 GB) no se incluyen en el repositorio. El APK/instalador original los extrae en `files/AssetAssistant/`; sobre esa base se aplican los archivos anteriores.

---

## Características implementadas

### Vibración
- Enviada como **reporte HID Bluetooth 0x11 (78 bytes)** con CRC-32 IEEE (semilla `0xA2`) mediante `BluetoothHidHost.sendData`, refrescado continuamente (~32 ms) mientras dura cada vibración.
- La API estándar `Vibrator` de Android **no** hace vibrar físicamente a este mando; por eso se usa HID directo, igual que DS4Vibe.
- Dos motores independientes (byte 6 = rápido/pequeño, byte 7 = lento/grande).
- Se activa al recibir daño, al infligir daño y con el *rumble* genérico de Rewired; detalle completo en `docs/VIBRACION_Y_LUZ.md`.

### Light bar
- `LightsManager` + byte de LED del reporte HID.
- Cian fuera de combate; en combate cambia según el % de PS del Pokémon activo del jugador (verde > 50 %, ámbar 25–50 %, rojo 1–25 %, rojo intenso a 0 PS).

### Mods y correcciones de assets
- Shaders híbridos (base Android + shaders del mod) para evitar fallos de plataforma 19/Switch.
- Manifiesto de assets `BpdPkg_mod.bin` adaptado para resolver `FileNotFound` de bundles nuevos.
- 251 bundles base restaurados y bundles base parcheados con entradas extra para los pathID del mod.
- Mallas Mesh con 4 bytes extra corregidas (`fix_meshes.py`).
- Bundles UI oscuros de Luminescent/Latam con iconos DS5 fusionados.
- Pokébolas de la maleta corregidas (`ob1001_00/01`).
- Comandos `ev_script` de Luminescent portados al port Android (reseteador de Pokémon estáticos en la Liga, colisionadores del gimnasio de Ciudad Eterna, cambio de forma de Mewtwo, comprobación de instalación).
- TMs y Everlasting Candy de uso infinito (no se consumen al usarlos) y captura sin penalización por nivel del Pokémon salvaje.
- Menú contextual del equipo (Cambiar Movimientos / Cambiar Nombre) y **Incienso** con selección de flor y encuentros regionales (slots duales GBA en hierba/agua).
- **Repel Infinito** (objeto clave con mensajes `SS_bag_371/372` y atajo de campo), **shiny 1/512** (8 tiradas por Pokémon generado) **Relearn TMs** (los movimientos de las MT de la maleta aparecen en el recordador) **formas regionales** en encuentros de Incienso, **IV/EV en el resumen** (Stats/IV/EV con botón X), juez de cajas con IV exacto y **tipo real de Hidden Power** en resumen/gestor de movimientos.
- **Pickup** con tablas por level cap, **Battle Revolver**, **Trainer Double Battle** (flag 2196), **Visible Shiny Eggs**, **formas regionales en el Subterráneo**, **More Time Flags** (flags 4100..4119), **Battle Escape Flag** (flag 2591), **Wild Held Item Rates** (Frisk/Ojos Compuestos/Super Luck), **TM10 Hidden Power** y **Explorer Kit** de regalo en la mochila, **NPC Collision Audio**, **nuevas Poké Balls** (IDs 1..37), **Surf End Check** en el Mundo Distorsión, **Turn Counter** (work 449), **Contest NPC Forms** (formas y shiny en Concurso) y **Battle Handlers** (Sharpness, Iron Fist/Mega Launcher al 1.5x, Gale Wings sin PS lleno, Run Away, Stance Change, Zen Mode, Shields Down, Schooling y todos los Move Handlers de Luminescent: Return, Frustration, Magnitude, Bide, Pursuit, Thief, Secret Power, Sky Drop, etc.) y **soporte de especies >493** (Kleavor, Ursaluna, Wyrdeer, Sneasler, Overqwil, etc.).
- **Static Held Items**, **Swarm Forms** (formas empaquetadas en slots `tairyo` con ruta de catálogo y nombre sin bits de forma) y **Fake StopData** (entidades `STOPDATA_<label>` como triggers de scripts).
- **Todos los Pokémon en rutas** (`patch/encounters.py` + `patch/encounters_plan.json`): las 513 especies válidas de Luminescent 2.2F aparecen en `FieldEncountTable_d` y `FieldEncountTable_p` (205 especies faltantes por tabla), repartidas por bioma, zona de su preevolución y nivel (starters en rutas iniciales, fósiles en minas/cuevas, Eeveelutions en lugares temáticos, nuevas especies en hábitats acordes y legendarios en sus localizaciones canónicas con nivel 50/70/80). Se preservan formas regionales/GBA, slots especiales (día/noche/tairyo/swayGrass) y no se pierde ninguna especie original.

---

## Créditos y avisos

- **Luminescent Platinum**: equipo de Luminescent.
- **Traducción Latam 2.2F-49-rev3**: autores del parche Latam.
- **DS5 Replacements**: autores del paquete de iconos.
- **DS4Vibe**: referencia técnica para la vibración HID del DS4 (`instructions/DS4Vibe_instrucciones.txt`).
- Los scripts de este repositorio son de uso personal/educativo; no se distribuye contenido del juego base.
