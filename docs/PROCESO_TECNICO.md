# Proceso técnico (resumen de todo lo realizado)

## Base

- **APK original**: `bpdpkg1.1.apk` (port Unity de Pokémon Brilliant Diamond, `com.bpdpkg/com.unity3d.player.UnityPlayerActivity`, arm64-v8a, `targetSdk 29`). Se conserva intacto; nunca se modifica el original.
- **Mods**: Luminescent Platinum 2.2F BD + traducción Latam 2.2F-49-rev3 + DS5 Replacements.
- Datos activos del juego en el teléfono: `/sdcard/Android/data/com.bpdpkg/files/`.

## 1. Carga de assets (UnityFS / IL2CPP)

Problemas encontrados y solución:

1. **Bundles UnityFS de Luminescent** recomprimidos a **LZ4 tipo 3** (`recompress_unityfs.py`).
2. **38 mallas Mesh con 4 bytes extra**: se corrigieron reduciendo `byte_size` en 4 (`fix_meshes.py`).
3. **Shaders del mod en plataforma Switch (19)** fallaban en Android: se generó el bundle híbrido `merged_shaders` con shaders base Android (plataforma 18) conservando pathIDs base y del mod (`make_merged_shaders.py`).
4. **`FileNotFound` de bundles nuevos al salir de casa**: se reemplazó el manifiesto de assets por el de Luminescent adaptado, `BpdPkg_mod.bin` → `AssetAssistant/BpdPkg.bin` (10 919 912 bytes).
5. **251 bundles base restaurados** (incluye `ob1001_00/01`, necesario para las Pokébolas de la maleta) + bundles base parcheados con entradas extra para pathIDs del mod/shaders (`add_obj_entries.py`, `patched_*`).
6. **Bundles UI de Luminescent/Latam restaurados** y fusionados con los iconos DS5 (`merge_icons.py`, `fix_ui_sprites.py`): `sharedui`, `uiresidentwindow`, `tips`, `pokemon`, `zukan`. El SerializedFile de Switch se parchea a **target platform 13 (Android)**; sin eso fallan con "build target 38".
7. **Tema oscuro + iconos PS5** verificados en el menú X y demás menús; **Pokébolas de la maleta** sin fallo rosa.

## 2. APK (`bpdpkg1.1_final_bt.apk`)

Cambios respecto al original (ver `repack_bt.py`):

- `AndroidManifest.xml` → `patch/AndroidManifest_bt.xml`: añade `BLUETOOTH`, `BLUETOOTH_ADMIN`, `BLUETOOTH_CONNECT` a los permisos existentes (`VIBRATE`, `LIGHTS`, `INTERNET`, `WRITE_EXTERNAL_STORAGE`).
- `lib/arm64-v8a/libil2cpp.so` → `libil2cpp_final.so` (original + hook).
- **Nuevo** `classes2.dex` con `com.bpdpkg.Ds4Hid`.
- **Nuevo** `lib/arm64-v8a/libbpdpkgds4.so` (JNI `nativeSendData`).
- Vídeos de apertura: intro en español para `sp` y `en`, el resto reducidos a un stub de 1 693 bytes, `movie_dia_op_loop.webm` reemplazado (Latam). Salen de `patch/data/overlay_movies/`.
- Firma: debug keystore (`~/.android/debug.keystore`, alias `androiddebugkey`, pass `android`), SHA-256 `8e5cc639ddda24fc494e35d5992c5a5ba042b34de2407feb5ee9c66425b3651a`.

## 3. Hook nativo (`hook_final.c`)

Se enlaza en direcciones fijas de `libil2cpp.so` (`hook_final.ld`):

```
.text2  0x12c28bc
.rodata 0x14ae250
.text   0x2339a34
.bss    0x344da10 (NOLOAD)
```

Símbolos importados resueltos con `--defsym` desde `libil2cpp.so`:

```
clock_gettime=0xbdb9a0
dlopen=0xbdba70
dlsym=0xbdd230
__android_log_print=0xbdcbb0
```

Funciones enganchadas (parches de 5 instrucciones a `tramp_*`):

| Hook | Dirección original | Función |
|---|---|---|
| `hook_sendvalue` | `0x13a4f78` | Rumble de Rewired (`VibVal`: `ampLow`, `ampHigh`) → motores DS4 |
| `hook_sample` | `0x18ec934` | Tick periódico (refresco/limpieza) |
| `hook_init` | `0x18eb584` | Tick + inicialización |
| `hook_apply` | `0x14b82e4` | `BattleViewUISystem.Apply`: lee PS (`self+0xD8` cur, `+0xDC` max, `+0xE1` `_pokeID`, `+0xE2` flag jugador) → color de luz y detección de daño |
| `hook_ui` | `0x16b8e24` | Marca combate activo |

- Vibración y LED se delegan vía JNI a `com.bpdpkg.Ds4Hid` (cargado con el ClassLoader de la aplicación).
- El light bar estándar usa `InputDevice.getLightsManager()` + `LightsSession.requestLights()`, con la lógica de `setup_dev()`/`set_light()`.
- La vibración **no** usa `Vibrator` (la API estándar no mueve físicamente a este mando): usa el reporte HID 0x11 con CRC-32 a través de `BluetoothHidHost.sendData` cada ~32 ms.

## 4. Helper HID (`Ds4Hid.java` + `ds4send.c`)

- `BluetoothManager.getAdapter()` → busca en `getBondedDevices()` la MAC `85:54:32:34:42:AA` (o nombre Sony/DualShock/Wireless Controller/DualSense); si no, `getRemoteDevice(MAC)`.
- `adapter.getProfileProxy(ctx, listener, 4 /*HID_HOST*/)` con `CountDownLatch` (4 s).
- Construye reporte de 78 bytes, motores en bytes 6/7, LED en 8..10, CRC-32 IEEE sobre `[0xA2]+rep[0..73]` en 74..77.
- Envía hex en minúsculas por `nativeSendData` (JNI `GetMethodID("sendData", "(Landroid/bluetooth/BluetoothDevice;Ljava/lang/String;)Z")`), con respaldo por reflexión.
- Hilo demonio `bdpDs4Hid`: reintenta init cada 2 s, envía mientras haya vibración (≤ 32 ms), manda `0/0` al parar, cambia LED con `sLedDirty`, y hace un pulso de confirmación al conectar (110 en motor grande, 260 ms).
- Logs: tag `BDPDs4`.

## 5. Compilación

Herramientas usadas en Termux: `aarch64-linux-android-clang` (clang 21), `ld.lld`, OpenJDK (`javac`, `java`), `d8`, `apksigner`, `android.jar` de la plataforma 34.

### Hook nativo

```bash
aarch64-linux-android-clang -Oz -fPIC -ffreestanding -fno-stack-protector \
  -fno-asynchronous-unwind-tables -I/data/data/com.termux/files/usr/include \
  -c patch/hook_final.c -o hook_final.o

ld.lld -T patch/hook_final.ld \
  --defsym=clock_gettime=0xbdb9a0 --defsym=dlopen=0xbdba70 \
  --defsym=dlsym=0xbdd230 --defsym=__android_log_print=0xbdcbb0 \
  -o hook_final.elf hook_final.o

# Requiere libil2cpp.so original en el directorio de trabajo
python3 patch/patch_final.py     # genera libil2cpp_final.so
```

### Helper Java + JNI

```bash
JAR=$ANDROID_HOME/platforms/android-34/android.jar
mkdir -p classes dex
javac --release 11 -Xlint:-options -classpath "$JAR" -d classes \
  patch/ds4src/com/bpdpkg/Ds4Hid.java
d8 --lib "$JAR" --min-api 29 --output dex $(find classes -name '*.class')
cp dex/classes.dex classes2.dex

aarch64-linux-android-clang -shared -fPIC -O2 -Wl,-z,max-page-size=16384 \
  -o libbpdpkgds4.so patch/ds4jni/ds4send.c -llog
```

### Empaquetado y firma

`repack_bt.py` espera en el directorio de trabajo: el APK original (`/sdcard/Download/POKEMON_MOBILE_BDP_PKG/bpdpkg1.1.apk`), `AndroidManifest_bt.xml`, `libil2cpp_final.so`, `classes2.dex`, `libbpdpkgds4.so` y `overlay_movies/` (con la estructura `assets/Movie/dia/Opening/...`).

```bash
python3 patch/repack_bt.py bdp_unsigned_bt.apk
apksigner sign --ks ~/.android/debug.keystore --ks-pass pass:android \
  --key-pass pass:android --ks-key-alias androiddebugkey \
  --out bpdpkg1.1_final_bt.apk bdp_unsigned_bt.apk
adb install -r bpdpkg1.1_final_bt.apk
adb shell pm grant com.bpdpkg android.permission.BLUETOOTH_CONNECT
```

## 6. Verificación

- `logcat -s BDPHook BDPDs4`: detección de daño (`hit p=0/1 ...`), HID listo/ok y cambios de LED.
- `dumpsys input`: el mando aparece como `Wireless Controller` (Sony `054C:09CC`, MAC `85:54:32:34:42:AA`) con `Events 9/10/11`.
- `PadTest` (app de diagnóstico usada durante el desarrollo, ya desinstalada) confirmó `vibratorIds=[0,1]`, luces RGB y que `Vibrator` no produce vibración física; la vía que funciona es HID directo.
- El icono/menús se verificaron visualmente con capturas (`adb exec-out screencap -p`).

## 7. Limitaciones conocidas

- La vibración HID requiere que el mando esté conectado por Bluetooth al teléfono antes de abrir el juego (si se conecta después, el helper reintenta cada 2 s y al obtener el proxy envía el pulso).
- Depende de la API oculta `BluetoothHidHost.sendData` (disponible en esta ROM; en otras podría estar restringida).
- Quedan sin integrar los 59 Effects nuevos y los 6 bundles `pm0087_12_*` del mod (no bloquean el juego).
- El repositorio no incluye los datos base del juego (~5,9 GB).

## 8. Correcciones de compatibilidad Android (Centro Pokémon y velo azul)

- **Enfermera / fatal error de instalación**: `Dpr/ev_script` (Luminescent) contiene en `common_scr` → `ev_heal_p01` dos comprobaciones que usan el comando personalizado `_INSTALL_CHECK` (opcode 1241), añadido por el exefs de Luminescent. El `libil2cpp.so` del port Android no lo implementa, así que la variable 246 nunca vale 69 y el script salta a `ev_block_player_bad_exefs`: muestra «Algo no va bien con la instalación de tu mod» y deja el diálogo bloqueado sin curar.
  - Primer intento fallido: sustituir los dos `IFVAL_JUMP` por `_NOP` rompía el script (la enfermera no respondía).
  - Solución aplicada: conservar los comandos y cambiar solo los operandos de comparación (`ev_heal_p01`): `var246 == 49.0` pasa a `var246 == -999.0` y `var246 != 69.0` pasa a `var246 == -999.0` (cadena `EQ`). El script sigue el flujo normal de bienvenida, pregunta, curación y despedida.
  - Bundle resultante: `patch/data/ev_script` (md5 `8ce3e3fd66b96388e9ec18b5aae0cfc3`).
- **Sombras/velos de niebla en combate (azul, blanco o amarillo)**: el fondo de batalla `Environments/bg/arenas/ground/g001` y el `scene_battle` son los de Android, pero `BattleRenderSettings_g001` (en `Dpr/scriptableobjects/gamesettings`) activa en `Daytime` una niebla azul intensa (`FogNearColor (0.227,0.518,0.839)`, `FogFarColor (0.388,0.765,1.0)`, `FogStart 20`, `FogEnd 85`) que en el render Android cubre árboles, rocas y entrenador con un velo azul.
  - Solución aplicada inicialmente: `BattleRenderSettings_g001.Daytime.FogEnable = false`. Al aparecer el mismo tipo de velo en blanco/amarillo en otras horas/arenas se amplió con `patch/fix_fog.py`: pone `FogEnable = 0` en los cinco tramos horarios (`Morning`, `Daytime`, `Evening`, `Night`, `Midnight`) de los 175 `RenderSettings` de `gamesettings`: batalla (78), subterráneo (20), salas (17), PalRoom (12+variantes), campo/rutas/ciudades (8), gimnasios (8), cuevas (5), bosque (1), Unión (1), etc. (327 nieblas y 875 valores `Blurry` desactivados). Se mantiene `g001` original.
  - Bundle resultante: `patch/data/gamesettings` (md5 actual `33f93c18332ee06dcfd5a1a2ce7a7373`; incluye niebla/blur y la redistribución de encuentros de la sección 12).
- `patch/tools/apply_data.sh`, `docs/INSTALACION.md` y `README.md` actualizados para copiar también `ev_script` y `gamesettings`.
- Diagnóstico adicional: en `/sdcard/Android/data/com.bpdpkg/files/` quedaron carpetas duplicadas de `Battle`, `Dpr`, `DigFossil`, `Effects` y `UnderGround` creadas por copias antiguas fuera de `AssetAssistant/`; son residuos, no los usa el juego.

## 9. Comandos `ev_script` de Luminescent portados al hook nativo

El bundle `ev_script` de Luminescent usa cinco opcodes que no existen en el enum `EvCmdID` del `libil2cpp.so` Android (`CMD_NAME_END = 1235`). En Android, `RunEvCmd` los manda al caso por defecto y devuelve `true` sin hacer nada. Se añadió `patch/hook_evcmd.c` enganchado al inicio de `Dpr.EvScript.EvDataManager::RunEvCmd` (`0xeb7d74`, trampolín `tramp_cmd`):

| Opcode | Comando | Uso en Luminescent | Implementación |
|---|---|---|---|
| 1237 | `_TEMOTI_BOX_FORMNO` | `c10r0101` → `ev_c10r0101_reset_man_select_pokemon` | `GetPokemonParam` + `GetPokemonFormNo` → escribe el resultado en la variable de trabajo indicada |
| 1239 | `_RELEASE_BOX_POKE` | 34 scripts `ev_c10r0101_reset_man_*` (Reseteador de estáticos de la Liga) | `BoxPokemonWork.ClearPokemon(tray, pos)` o `PokeParty.RemoveMember(pos)` si `tray <= -1` |
| 1240 | `_TOGGLE_COLLISION_BOX` | 36 usos en `c04gym0102` (gimnasio de Eterna: `Wall1..4`, `SprinklerWall1/2`) | `GameObject.Find(nombre)` → `GetComponent(Type BoxCollider)` → `Collider.set_enabled(valor != 0)` |
| 1241 | `_INSTALL_CHECK` | `common_scr` → `ev_heal_p01` (enfermera) | `PlayerWork.SetInt(var, 69)` (además se mantiene el parche de comparaciones en `ev_script`) |
| 1248 | `_CHANGE_FORMNO` | `t07pc0102` → `ev_t07pc0102_nurse_mewtwo_change` | `CoreParam.ChangeFormNo(param, forma, null)` + `ZukanWork.SetPoke(param, 3)` |

- La instancia nativa de `EvDataManager` se lee con los offsets verificados en el binario: `_evData` en `+0x468`, `_evArg` en `+0x480`; `Il2CppArray` tiene `max_length` en `+0x18` y los `Aregment` empiezan en `+0x20` (`argType` +0, `data` +4); `EvScriptData.EvData` está en `+0x10`.
- Direcciones de métodos usadas con `--defsym`: `RunEvCmd=0xeb7d74`, `EvData.GetString=0x1149e48`, `GetPokemonParam=0xebf320`, `GetPokemonFormNo=0xebf3ec`, `PlayerWork.GetInt=0x1569ef8`, `SetInt=0x1574a20`, `get_playerParty=0x1569c60`, `RemoveMember=0x181bb90`, `BoxPokemonWork.ClearPokemon(int,int)=0x14c0ae0`, `CoreParam.IsNull=0x1814d6c`, `IsEgg=0x1811bdc`, `ChangeFormNo=0x1812ac4`, `ZukanWork.SetPoke(PokemonParam,g)=0x10150e4`, `GameObject.Find=0x1e853a0`, `GameObject.GetComponent(Type)=0x1e7cae4`, `Collider.set_enabled=0x233edcc`.
- El código nuevo va en el hueco libre `.text3` (`0x1561d14`, 4085 bytes) y el trampolín `tramp_cmd` en `.text`; `patch/patch_final.py` copia `.text3` y aplica el salto en `0xeb7d74`.
- Compilación: `bash patch/tools/build_hook.sh` desde el directorio con el `libil2cpp.so` original; empaquetado y firma igual que en el apartado 5. APK generado en esta ronda: `/sdcard/Download/POKEMON_MOBILE_BDP_PKG/bpdpkg1.1_evcmd.apk` (misma firma debug).

## 10. Otros parches de Luminescent portados

- **TMs infinitas y Everlasting Candy**: `patch/hook_items.c` engancha `ItemWork::SubItem` (`0x12b670c`, trampolín `tramp_subitem`). Si el objeto es `Everlasting Candy` (ID 1825 en la ItemTable de Luminescent 2.2F/Latam) o `ItemWork::IsWazaMachine(itemno)` (`0x12b75e4`) devuelve `0` sin restar unidades; en cualquier otro caso llama al original. No se portó el aviso de UI de TM de un solo uso (texto cosmético).
- **Captura sin penalización por nivel**: `Dpr.Battle.Logic.MainModule::NeedReduleHighLevelCaptureRate` (`0x17af9d8`) se sustituye por `mov w0, wzr; ret` en `patch_final.py` (parche de 8 bytes). Equivale al `Catch Rate Fix` de Luminescent.
- El APK `bpdpkg1.1_evcmd.apk` instalado en el teléfono (actualización `17:44`, misma firma debug) incluye ambos cambios además de los comandos del apartado 9.


## 11. Party Context Menu, Incienso, Repel Infinito y Shiny Rates

- **Party Context Menu** (`patch/hook_menu.c`): añade las opciones 112 (Cambiar Movimientos, usando `CoreParam.CollectRemindableWaza` + UI de relearner) y 113 (Cambiar Nombre, usando el teclado de nombre del juego) al menú contextual del equipo. Engancha `mnu_add_stub` en `0x118e58c` (sustituye el `List.Add(Cancel)` final), `mnu_select_hook` en `0x118fa64` y `mnu_name_done_hook` en `0x11732a8`.
- **Incienso** (`patch/hook_incense.c`): engancha `UIBag.__c__DisplayClass123_1.b__11` (`0x1229e3c`). Para el objeto 1833 abre el menú contextual con IDs 114..120 según `WK_INCENSE_SLOT` (495) y flags 2561..2565, muestra `SS_bag_368`, y al elegir guarda el slot y muestra `SS_bag_369/370` (recarga la lista de la maleta al cerrar). `PlayerWork.get_DoubleSlot` (`0x1570050`, stub `mov w0,wzr; ret`) se parchea a `mnu_inc_doubleslot` para devolver `WK_INCENSE_SLOT`; los encuentros base aplican `gbaRuby..gbaLeaf` en slots duales. Para agua se engancha `FieldEncount.SetEncountData` (`0x117a2e4`) y se sustituye el slot 4 por `gbaDualSlot[2]`.
- **Repel Infinito** (ID 1835, flag 2195): mismo hook `b__11`, alterna la flag y muestra `SS_bag_371/372`; se enganchan `FieldManager.CheckAvailableFieldItem` (`0x11ae8ac`), `FieldManager.UseFieldItem` (`0x11aee4c`, salta al label `ev_keyitem_infiniterepel`), `EncDataSave_CanUseSpray` (`0x1100e50`) e `ItemWork.IsUseSpray` (`0x12b7990`) para que la flag bloquee encuentros.
- **Shiny Rates**: `InitialSpec..ctor` (`0x1818ee0`) fija `rareTryCount` (+0x45) a 8 en vez de 1 (1/512).
- **Relearn TMs**: `CoreParam.CollectRemindableWaza` (`0x18103dc`) se engancha para añadir los movimientos de las MT que el jugador tiene en la maleta y que el Pokémon puede aprender (tabla `ItemTable.WazaMachine` vía `PmlUse.itemPrmTotal`, `PlayerWork.GetItem`, `CoreParam.CheckWazaMachine` y `HaveWaza`).
- **Disabled Time Travel Penalty**: `SystemTimeWork.IsPenalty` (`0x1860a0c`) se sustituye por `mov w0,wzr; ret` (parche de 8 bytes).
- **Blur/DoF en cueva y campo**: además de `Blurry = 0` en los `RenderSettings`, `EnvironmentController.OnUpdate` (`0x1147ff8`) leía el campo `_Blurry` del componente y lo escribía en `SmartPoint.Rendering.DepthOfField.blurry` (`0x114805c`). Se parchea `str w19,[x8,#0x38]` por `str wzr,[x8,#0x38]` para forzar siempre 0 y desactivar el desenfoque radial en interiores/campo.
- **DepthOfField.Update** (`0x185c230`): devolver `CommandBuffer` vacío desde `Build` dejaba en blanco los combates (rompía la cadena de copia del frame), así que se revirtió. En su lugar se sustituye el inicio de `DepthOfField.Update` por `ret`: no se actualiza el vector global `FOCAL_COEFF` del shader DOF (queda a cero), manteniendo intacto `Build`.
- **Formas regionales en encuentros** (`wild_forms`): `FieldEncount.LastProc` (`0x1178814`) decodifica `Enemy[i]` con formato `species | (form << 16)`, guarda la forma baja en `karanaForm` (+0x50) y la alta para dobles, y `FieldManager.GetFormNo` (`0x11ac818`) devuelve la forma correspondiente (Shellos/Gastrodon/Unown como el original); la llamada de segundo Pokémon en doble (`0x11abf68`) se redirige a `mnu_inc_getform_hi`.
- **EV/IV en cajas (parcial)**: `BoxStatusPanel.GetJudgeTextCode` (`0x1339c38`) se engancha para devolver `SS_box_590..613` (IV exacto con color) o `SS_box_577` si está hiperentrenado, usando `CoreParam.IsTrainingDone` y `GetTalentPower`.
- **EV/IV en resumen**: se reemplazan `PokemonStatusPanelAbility.SelectRaderChartIndex` (`0x14e8698`), `OnUpdate` (`0x14e8a70`, botón X cicla Stats→IV→EV) y `Setup` (trampolín `tramp_psa_setup` en `0x14e7d38`). Se rellenan los textos de los 6 stats con `SS_box_018`/`SS_box_026`, IV exacto `SS_box_590..613` o `SS_box_577`, y EV, usando `MessageWordSetHelper.SetDigitWord` y `UIText.SetupMessage`.
- **Hidden Power UI**: se registra el Pokémon activo en `PokemonStatusWazaItem.Setup` (`0x1187148`), `WazaManagePokemonStausPanel.Setup` (`0x10a902c`) y `BoxStatusPanel.SetUp` (`0x1338840`) mediante trampolines; las 4 llamadas UI a `WazaDataSystem.GetType` (`0x10a9878`, `0x1187228`, `0x1188cb0`, `0x1339694`) se redirigen a `mnu_inc_gettype_ui`, que para el movimiento 237 (Hidden Power) devuelve `CoreParam.GetMezapaType` del Pokémon activo.
- **Regalo TM10**: `BagItemPanel.ReloadItemList` (`0x129ecd8`) se engancha con trampolín para añadir TM10 (Hidden Power, item 337) y Explorer Kit (item 428) con `ItemWork.AddItem` si no se tienen. Nuevo hueco `.text5` en `0xef455c`.
- **Pickup changes**: `Dpr.EncountTools.GetMonohiroiItem` (`0xe9d134`) se sustituye por `mnu_inc_pickup`: usa la columna de `MonohiroiTable` según el índice de level cap del nivel (`16,19,26,33,39,44,49,53,56,60,62,78,85,100`) y elige el objeto con `UnityEngine.Random.Range`, igual que Luminescent.
- **Battle Revolver**: `BUIActionList.PreparaNext` (`0x14b04fc`) se engancha con trampolín `tramp_prepara` para reordenar los hijos del layout de botones al moverse por el menú de combate.
- **Trainer Double Battle**: `Dpr.EncountTools.SetupBattleTrainer` (`0xe9b3ac`) se engancha con trampolín `tramp_setuptrainer`; si el flag 2196 (`FLAG_TRAINER_DOUBLE`) está activo, fuerza `rule = 1` (doble).
- **Visible Shiny Eggs**: `GameData.DataManager.GetUniqueID` (`0x11da264`) se reemplaza por `mnu_inc_uniqueid`: para huevos devuelve icono shiny `21`/`121` (Manaphy 490) si `rareType != 0`, o `20`/`120` si no.
- **Formas del Subterráneo**: `UgPokeLottery.CreatePokemonParam_by_Tokusei` (`0x10f604c`) usa un stub en `0x10f622c` que escribe `monsno = monsNo & 0xffff` y `formno = monsNo >> 16` en `InitialSpec` antes de crear el `PokemonParam` (igual que Luminescent, sin `ChangeFormNo` posterior); `UgResManager.GetUgPokeData` (`0x140c460`) enmascara a 16 bits; `UgMainProc.CheckFormNo` (`0x140d138`) devuelve siempre `true`.
- **More Time Flags**: `DailyEventWork.ResetScriptFlag` (`0xf3aaa0`) se engancha con trampolín `tramp_resetscript` para limpiar también los flags diarios `TMFLG_LUMI_000..019` (4100..4119) con `FlagWork.SetFlag`.
- **Battle Escape Flag**: si `FLAG_CANT_ESCAPE` (2591) está activo, se impide huir: se reemplazan `MainModule.IsEscapeEnableBattle` (`0x17afb88`), `GetEscapeMode` (`0x17b0058`), `CanUseEscapeItem` (`0x17b009c`), `Section_UseItem_Core.canUseEscapeItem` (`0x18ae564`) y se engancha `Section_Escape.escape` (`0x193bb08`, trampolín `tramp_escape`).
- **Wild Held Item Rates**: `Dpr.EncountTools.SetWildPokemonItem` (`0xe9a768`) se reemplaza por `mnu_inc_wildheld`: si el primer Pokémon del equipo no es huevo y tiene Frisk (119), Ojos Compuestos (14) o Super Luck (105), usa tasas 60/20/20; si el primero es huevo, 50/5/45; si no, 0/0/100 (item3), y asigna el objeto con `CoreParam.SetItem`.
- **NPC Collision Audio**: `FieldPlayerEntity.CheckMapCollision_AfterCharacterHit` (`0x10c9e54`) se engancha con trampolín `tramp_bonk`; si el stick o la cruceta están activos, activa `_hit_se_request` (+0x209) para que suene el golpe contra NPC.
- **New Poké Balls (parcial)**: `Pml.Item.ItemManager.IsStrangeBall` (`0x1c10340`) se reemplaza por `mnu_inc_strangeball`: considera normales las bolas con ID 1..37 (38 bolas, incluidas las nuevas de Luminescent) en vez de solo 1..26; las rutas de modelo base ya generan `objects/ob0<ballId+200>_00`.
- **Surf End Check**: `FieldPlayerEntity.CheckEndSwim` (`0x10d54a0`) se engancha con trampolín `tramp_surfend`; en el Mundo Distorsión (zone 661) devuelve `false` para no cortar el surf.
- **Turn Counter**: en `BattleProc.<FinalizeCoroutine>d__32.MoveNext` (`0x1037010`) se redirige la llamada a `MainModule.LeavenOnErrorCoroutine` a `mnu_inc_leaven`, que obtiene el contador con `BattleViewBase.GetTurnCount` (`0x103f3f0`), guarda `WK_LAST_BATTLE_TURN_COUNTER` (449) con `PlayerWork.SetInt` y llama al original.
- **Contest NPC Forms**: `ContestDataModel.<CreateNPCPlayerData>b__0` (`0x1379dd0`) se reemplaza por `mnu_inc_contest_pred` (compara el nivel con `npcData.monsNo & 7`). En `CreateNPCPlayerData`, `ldrh w8,[x8,#0x14]` (`0x1376370`) pasa a `ldrh w8,[x8,#0x2c]` para tomar `monsNo` del campo empaquetado `npcLevel`; la llamada a `SetPlayerCommonParam` (`0x13765f0`) se redirige a `mnu_inc_setcommonparam`, que fija `formNo`, `isRare` y `rareType` desde `npcLevel >> 16` y el bit shiny (`monsNo & 8`).
- **Especies >493 (Kleavor y evoluciones nuevas)**: el motor Android limita `PersonalSystem.GetDataID` / `GetDataID_AddPersonal` / `GetMonsName` / `GetMonsLabel` a 493 especies (devolviendo la entrada 0 = Huevo para Kleavor 900, etc.). Se cambiaron esos 5 límites a 1025 en `patch_final.py`; verificado en vivo con Kleavor salvaje nivel 50 (nombre, modelo, tipos, stats y ataques correctos).
- **Battle Handlers (habilidades, fase 1)**:
  - `Handler.Tokusei.handler_TetunoKobusi` (`0x1112244`), `handler_MegaLauncher_Pow` (`0x112c56c`) y `handler_HayateNoTsubasa` (`0x112c7d4`) se reemplazan por `mnu_inc_ironfist`, `mnu_inc_megalauncher` y `mnu_inc_galewings` con los valores de Luminescent (1.5x en Iron Fist/Mega Launcher y Gale Wings sin exigir PS lleno).
  - `BTL_CLIENT.checkForbidChangeEscapeCommon` (`0xf4fee0`) se engancha con trampolín `tramp_runaway`: si la habilidad es Run Away (50) devuelve `CANTESC_NULL` (5).
  - **Sharpness** (habilidad 292): se amplía la tabla de `Handler.Tokusei..cctor` (`0x113285c` pasa de 241 a 242 entradas y la llamada a `il2cpp_array_new` en `0x1132864` se redirige a `mnu_inc_tokusei_newarray`), que añade la entrada con un `HandlerGetFunc` cuyo `MethodInfo` es una copia del de un handler existente con `methodPointer` apuntando a `mnu_add_sharpness`. Éste crea perezosamente un `EventHandlerTable[]` con `EventHandler(WAZA_POWER=70, mnu_sharpness_power)` usando las clases de `EventHandler`, `EventHandlerTable` y su array. El callback multiplica `WAZA_POWER_RATIO` por 1.5 (`FX32 6144`) para los movimientos de corte.
- Espacio: el código nuevo va en `.text4`/`.text5`; algunas funciones de batalla van en `.text3` (`0x1561d14`), y las features de la sección 13 en `.cave7` (`0xf5ed34`).
- Pendiente de portar: resto de Battle Handlers (campo/clima, lado, más habilidades), Mega Evolución, ajustes de guardado (Level Cap, Exp. Share global, Afecto), Dex Form Flags/expansión y features que dependen de JSON de Luminescent. (Sounds Encounters se omite: en Android `get_DoubleSlot` ya se usa para los slots duales del Incienso y los flags 1754..1758 no se activan en los scripts de 2.2F).

## 12. Encuentros salvajes: todas las especies en rutas

- **Objetivo**: activar las 513 especies válidas de Luminescent 2.2F (493 base + 20 nuevas: Litwick/Lampent/Chandelure, Sylveon, Pikipek/Trumbeak/Toucannon, Obstagoon, Perrserker, Cursola, Sirfetch'd, Mr. Rime, Wyrdeer, Kleavor, Ursaluna, Sneasler, Overqwil, Tinkatink/Tinkatuff/Tinkaton) en las tablas de encuentros salvajes de ambas versiones, `FieldEncountTable_d` (Diamante) y `FieldEncountTable_p` (Perla), dentro de `Dpr/scriptableobjects/gamesettings`.
- **Estructura**: cada `FieldEncountTable_*` tiene 183 entradas: 158 zonas reales (`zoneID >= 0`, mapeadas 1:1 con `ZONES`) y 25 tablas especiales con `zoneID = -1` que se dejan intactas. Cada entrada conserva `ground_mons` (12), `tairyo` (2), `day` (2), `night` (2), `swayGrass` (4), `water_mons` (5), `boro_mons`/`ii_mons`/`sugoi_mons` (5 cada uno) y los slots GBA (`gbaRuby..gbaLeaf`), `Nazo` y `AnnoonTable`.
- **Datos**: `PersonalTable` de `personal_masterdatas` (513 especies válidas, tipos) y `EvolveTable` (método/nivel de evolución) para inferir hábitats y niveles; nombres de especies/zonas de `exlaunch/src/mod/data/species.h` y `zones.h`.
- **Método** (`patch/encounters.py`, plan determinista en `patch/encounters_plan.json`):
  - Se detectan las especies ausentes en los slots de encuentro de cada tabla (205 por tabla; 17 especies sólo existían como formas regionales empaquetadas en slots GBA, por lo que también se añade su forma base a rutas normales).
  - Se sustituyen únicamente slots duplicados de `ground_mons`/`water_mons`/pesca, empezando por los índices altos (menor probabilidad), sin tocar slots con formas empaquetadas (`monsNo >> 16 != 0`, p. ej. Shellos/Gastrodon Mar Este) ni especies que quedarían con 0 apariciones. Se preservan intactos `tairyo`, `day`, `night`, `swayGrass`, `Nazo`, `AnnoonTable` y `gba*`.
  - **Criterio de reparto**: evoluciones cerca de la zona de su preevolución, bioma y tipos predominantes; starters en rutas iniciales (Bulbasaur/Charmander/Squirtle en 201/202/203; Turtwig/Chimchar/Piplup en 202/203/204); fósiles en minas/cuevas (Oreburgh, Mt. Coronet, Isla Hierro, Wayward, Ruinas); Eeveelutions en lugares temáticos (Leafeon en Bosque Eterna, Glaceon en Ruta 217, Vaporeon/Jolteon/Flareon en rutas de agua/electricidad/fuego); nuevas especies en hábitats acordes (Litwick/Lampent/Chandelure en Vieja Mansión/Torre Perdida/Cueva Retorno, Tinkatink en mina, Wyrdeer/Sneasler en nieve, etc.).
  - **Legendarios/míticos**: localizaciones canónicas/temáticas (trío del lago en los tres lagos, Dialga/Palkia/Arceus en el Monte Corona, Giratina en Cueva Retorno, Heatran en Monte Ígneo, Regigigas en Templo Puntaneva, Cresselia en Manantial Despedida, Darkrai en Vieja Mansión, Shaymin en Ruta 224, Deoxys en Ruta 224, aves en Acuity/Ruta 222/Ruta 227, etc.) con niveles 50 (eventos/trío del lago), 70 (Ramanas Park/legendarios clásicos) y 80 (Arceus).
  - **Ajustes de nivel**: Hitmonlee/Hitmonchan/Hitmontop lv20 (Tyrogue evoluciona lv20), Ninjask/Shedinja lv20 (Nincada lv20), Furret en Ruta 205 Norte lv17 (Sentret evoluciona lv15), Ambipom lv32, Lickilicky lv33 y Obstagoon lv35.
- **Resultado**: 205 cambios por tabla (410 en total), cobertura 513/513 especies en `_d` y `_p`, 0 especies originales perdidas, 0 slots empaquetados modificados. Bundle `patch/data/gamesettings` con md5 `33f93c18332ee06dcfd5a1a2ce7a7373` (35 569 770 bytes), copiado a `/sdcard/Android/data/com.bpdpkg/files/AssetAssistant/Dpr/scriptableobjects/gamesettings`. Verificado con UnityPy; pendiente de confirmación en vivo al abrir el juego.
- **Uso**: `python3 patch/encounters.py [ruta_bundle]` (por defecto `patch/data/gamesettings`); valida los valores antiguos antes de cambiar, comprueba la cobertura 513/513 y guarda el bundle con UnityPy. Backup del bundle anterior en el dispositivo/temporal antes de aplicar.

## 13. Static Held Items, Swarm Forms y Fake StopData

- **Static Held Items**: `FieldManager.EventWildBattle(mons, lv, ...)` (`0x11ac9f0`) crea el equipo salvaje de evento con `Dpr.EncountTools.CreateSimpleParty` y luego llama a `PokeParty.GetMemberPointer` (`0x11acb3c`). Se redirige esa llamada a `mnu_inc_eventwild_item` (en `.cave7`), que asigna el objeto equipado al miembro 0 con `mnu_inc_wildheld` y un `UnityEngine.Random.Range(0,100)` antes de devolver el miembro pedido. Así los encuentros estáticos/evento también pueden llevar objeto (bug vanilla corregido en Luminescent 2.0F).
- **Swarm Forms**: los slots `tairyo` pueden guardar `monsNo | (formNo << 16)` (p. ej. Gastrodon Mar Este `65959` en Ruta 213/Ruta 230).
  - En `TairyouHasseiPokeManager.Loading` (`0x186163c`, llamada a `System.String.Format`) se sustituye la construcción de la ruta por el thunk `mnu_inc_swarm_load` → `mnu_inc_swarm_path`: descompone especie/forma, obtiene el catálogo con `GameData.DataManager.GetPokemonCatalog` (`0x11d5158`, usando `PersonalSystem.GetPersonalData` y `sex` en `+0x2e`) y concatena `"pokemons/field/"` con `AssetBundleName` del catálogo (`+0x28`). Si falla, cae al `String.Format` original.
  - En `MessageWordSetHelper.GetWordDataModel` (`0x1718654`, cola a `MessageManager.GetNameMessageDataModel`) se redirige a `mnu_inc_mons_word`, que enmascara `label & 0xffff` para que el nombre de las especies con forma empaquetada no falle.
  - `ZoneWork.TairyouHassei_ZoneID` (`0x1013554`) se reemplaza por `mnu_inc_swarmzone` (llama al original y devuelve `385`, Ruta 213, igual que Luminescent).
- **Fake StopData**: permite que entidades de evento cuyo nombre empiece por `STOPDATA_` actúen como trigger sin estar en `StopData_*` masterdata.
  - `FieldEventEntity.Awake` (`0x11a0da4`, trampolín `tramp_fe_awake`) pone `checkHeight = true` (`+0x108`) si `_enityName` (`+0x18`) empieza por `STOPDATA_`.
  - `EvDataManager.OnEventEnter` (`0xeaae10`, trampolín `tramp_onevententer`) comprueba tras el original: jugador activo (`EntityManager.get_activeFieldPlayer` `0x1102bb4`), `currentSequence == 4096` (`+0x5c`), que los campos de entidad de evento del EvDataManager estén vacíos (`_liftEntity` `+0xf0`, `_nagisaGymGearEntity` `+0x100`, `_nomoseGymSwitchEntity` `+0x108`, `_eyePaintingEntity` `+0x110`, `_embankmentEntity` `+0x118`, `_doorEntity` `+0xc8`), nombre `STOPDATA_...`, y que `locatorIndex` (`+0xf0`) sea 500 o que `PlayerWork.GetInt(locatorIndex) == clipIndex` (`+0xf8`). Si se cumple, corta la entrada del jugador (`FieldPlayerEntity.StopCrossInputAndBicycle` `0x10d20d4`) y ejecuta `EvDataManager.JumpLabel` (`0xea1624`) con el texto tras `STOPDATA_` (subcadena creada con `String.FastAllocateString`).
- **Trampolines nuevos** (`.text5`): `tramp_swarmzone`, `tramp_onevententer`, `tramp_fe_awake`; código nuevo en `.cave7` (3324/4076 bytes). APK reconstruido, firmado e instalado como `bpdpkg1.1_evcmd.apk`.
