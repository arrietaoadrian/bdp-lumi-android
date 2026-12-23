# Vibración y barra de luz: cuándo funciona cada cosa

Implementado en `patch/hook_final.c` (hooks sobre `libil2cpp.so`) y `patch/ds4src/com/bpdpkg/Ds4Hid.java` (reporte HID).

## Barra de luz (LED del DS4)

Se envía por dos vías a la vez: `LightsManager` (light bar estándar) y el byte de LED del reporte HID, para que el color no se pierda mientras se envían reportes de vibración.

| Situación | Color |
|---|---|
| Al detectar el mando / iniciar el juego | Cian fijo `R44 G200 B255` (`0xFF2CC8FF`) |
| Fuera de combate | Cian (vuelve tras ~1,5 s sin actividad de combate o al terminar la vibración) |
| Combate, PS activo > 50 % | Verde `R30 G230 B90` (`0xFF1EE65A`) |
| Combate, PS activo 25 % – 50 % | Ámbar `R255 G194 B26` (`0xFFFFC21A`) |
| Combate, PS activo 1 % – 25 % | Rojo `R255 G42 B42` (`0xFFFF2A2A`) |
| Combate, PS activo 0 (debilitado) | Rojo intenso `R255 G26 B26` (`0xFFFF1A1A`) |
| *Rumble* genérico fuera de combate | Destello rosa `R255 G79 B163` (`0xFFFF4FA3`) al iniciar; los refrescos del rumble lo devuelven al cian |

- El color de combate refleja siempre al **Pokémon activo del jugador**, no al enemigo.
- Se actualiza cada vez que el juego refresca la barra de PS (`BattleViewUISystem.Apply`).
- Solo se reenvía cuando el color cambia.

## Vibración (reporte HID 0x11 con CRC-32, refresco continuo)

Formato del reporte de 78 bytes:

| Byte | Valor | Significado |
|---|---|---|
| 0 | `0x11` | Report ID de salida DS4 por Bluetooth |
| 1 | `0xC0` | Cabecera fija |
| 3 | `0x07` | Flags: rumble + LED |
| 4 | `0x04` | Flags extra LED |
| 6 | 0..255 | Motor pequeño / rápido (derecho) |
| 7 | 0..255 | Motor grande / lento (izquierdo) |
| 8–10 | R,G,B | Color del LED |
| 74–77 | CRC-32 LE | CRC-32 IEEE sobre `[0xA2] + reporte[0..73]` |

Se reenvía cada ~32 ms mientras la vibración está activa y se manda un reporte `0/0` al terminar.

### Disparadores

1. **Daño recibido por tu Pokémon** (lo más fuerte, ambos motores)
   - `pct = daño * 100 / PS máx` (tope 100).
   - Motor grande: `150 + 2*pct` (máx 255).
   - Motor pequeño: `2/3` del grande.
   - Duración: `140 + 6*pct` ms (máx 280 ms).
   - Si el golpe deja a 0 PS: grande 255, pequeño ~170, **360 ms**.

2. **Daño infligido al enemigo** (más suave)
   - Motor pequeño: `95 + 2*pct` (máx 190).
   - Motor grande: la mitad.
   - Duración: `80 + 4*pct` ms (máx 150 ms).

3. **Rumble genérico del juego (Rewired)**
   - Llega por `hook_sendvalue` con `ampLow`/`ampHigh` (0..1).
   - `ampLow` → motor grande; `ampHigh` → motor pequeño.
   - Pulsos de 140 ms refrescados cada ≤ 70 ms (o si la amplitud cambia > 25 %); se corta al caer a ≤ 3 o tras 140 ms sin refresco.

4. **Pulso de confirmación** al conectar el mando (una vez por proceso): motor grande 110 durante ~260 ms.

5. **Parada**: al vencer la duración, a los 140 ms sin rumble o a los 380 ms del último golpe se envía `0/0` y el LED vuelve a su color.

### Lo que no hace

- No vibra con pasos, menús, captura, curas, cambio de Pokémon ni entrada/salida de combatientes (salvo que el juego lo mande como rumble de Rewired).
- Los golpes críticos no tienen vibración distinta.
- El LED no indica efectividad del movimiento, estados alterados ni datos del enemigo.
- El helper HID busca la MAC `85:54:32:34:42:AA` o un dispositivo vinculado con nombre Sony / DualShock / Wireless Controller / DualSense.

## Verificación por logs

```bash
adb logcat -s BDPHook BDPDs4
```

- `BDPHook: hit p=1 dmg=7 cur=12 max=19 vib=...` → golpe detectado (p=1 jugador, p=0 enemigo).
- `BDPDs4: HID listo mando=85:...` → perfil HID Host obtenido.
- `BDPDs4: HID ok small=190 large=95 led=... active=true` → reporte aceptado por Android.
- `BDPHook: v=7` → dispositivo de entrada del mando detectado para `LightsManager`.
