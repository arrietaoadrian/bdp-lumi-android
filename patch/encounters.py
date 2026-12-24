#!/usr/bin/env python3
"""Activa todos los Pokémon válidos (513 especies de Luminescent 2.2F) en las
tablas de encuentros salvajes FieldEncountTable_d y FieldEncountTable_p del
bundle gamesettings, repartiéndolos por ruta/bioma/nivel de forma lógica.

- Respeta los slots especiales (día/noche/tairyo/swayGrass), las formas
  regionales empaquetadas (GBA y formas con bits altos) y los encuentros
  especiales (Nazo/AnnoonTable, etc.).
- Sólo sustituye slots duplicados de ground_mons/water_mons/pesca, bajando
  cada especie original como máximo hasta 1 aparición para no perder ninguna.
- Los niveles de evoluciones colocadas en zonas bajas y los legendarios se
  ajustan a niveles coherentes con los juegos originales/BDSP.
- El plan exacto (por tabla) está en patch/encounters_plan.json.

Uso: python3 patch/encounters.py [ruta_bundle]
"""
import json
import os
import shutil
import sys
import tempfile

import UnityPy

HERE = os.path.dirname(os.path.abspath(__file__))
PLAN_PATH = os.path.join(HERE, 'encounters_plan.json')
DEFAULT_BUNDLE = os.path.join(HERE, 'data', 'gamesettings')

SLOT_KEYS = (
    'ground_mons', 'tairyo', 'day', 'night', 'swayGrass',
    'water_mons', 'boro_mons', 'ii_mons', 'sugoi_mons',
)


def main():
    bundle = sys.argv[1] if len(sys.argv) > 1 else DEFAULT_BUNDLE
    with open(PLAN_PATH, 'r', encoding='utf-8') as f:
        plan = json.load(f)
    valid = set(plan['valid_species'])
    table_plans = plan['tables']

    env = UnityPy.load(bundle)
    found = {}
    for obj in env.objects:
        if obj.type.name != 'MonoBehaviour':
            continue
        try:
            tt = obj.read_typetree()
        except Exception:
            continue
        name = tt.get('m_Name')
        if name in table_plans:
            if name in found:
                raise RuntimeError(f'Duplicate {name} in bundle')
            found[name] = (obj, tt)

    missing_tables = set(table_plans) - set(found)
    if missing_tables:
        raise RuntimeError(f'No se encontraron tablas: {sorted(missing_tables)}')

    total_changes = 0
    for tname, changes in table_plans.items():
        obj, tt = found[tname]
        table = tt['table']
        by_zone = {}
        for entry in table:
            zid = entry['zoneID']
            if zid >= 0:
                if zid in by_zone:
                    raise RuntimeError(f'{tname}: zoneID duplicado {zid}')
                by_zone[zid] = entry

        touched = set()
        for ch in changes:
            zid = ch['zoneID']
            if zid not in by_zone:
                raise RuntimeError(f'{tname}: zona {zid} no existe')
            entry = by_zone[zid]
            slot = ch['slot']
            idx = ch['index']
            arr = entry[slot]
            if not (0 <= idx < len(arr)):
                raise RuntimeError(f'{tname}: indice fuera de rango z{zid} {slot}[{idx}]')
            if (zid, slot, idx) in touched:
                raise RuntimeError(f'{tname}: cambio duplicado z{zid} {slot}[{idx}]')
            touched.add((zid, slot, idx))
            m = arr[idx]
            if m['monsNo'] != ch['old']:
                raise RuntimeError(
                    f'{tname}: z{zid} {slot}[{idx}] esperaba {ch["old"]}, '
                    f'encontré {m["monsNo"]}'
                )
            if m['minlv'] != ch['oldMinLv'] or m['maxlv'] != ch['oldMaxLv']:
                raise RuntimeError(
                    f'{tname}: z{zid} {slot}[{idx}] niveles esperados '
                    f'{ch["oldMinLv"]}-{ch["oldMaxLv"]}, encontrados '
                    f'{m["minlv"]}-{m["maxlv"]}'
                )
            if (ch['old'] >> 16) or (ch['new'] >> 16):
                raise RuntimeError(f'{tname}: cambio con forma empaquetada en z{zid}')
            m['monsNo'] = ch['new']
            m['minlv'] = ch['minlv']
            m['maxlv'] = ch['maxlv']

        # Verificar cobertura de las 513 especies en los slots de encuentro.
        present = set()
        for entry in table:
            if entry['zoneID'] < 0:
                continue
            for key in SLOT_KEYS:
                for m in entry[key]:
                    if m['monsNo']:
                        present.add(m['monsNo'] & 0xffff)
        still_missing = sorted(valid - present)
        if still_missing:
            raise RuntimeError(f'{tname}: faltan especies {still_missing}')

        obj.save_typetree(tt)
        total_changes += len(changes)
        print(f'{tname}: cambios={len(changes)} cobertura={len(valid)}/{len(valid)}')

    with tempfile.TemporaryDirectory() as td:
        env.save(pack='original', out_path=td)
        produced = os.path.join(td, os.path.basename(bundle))
        if not os.path.exists(produced):
            candidates = [os.path.join(td, x) for x in os.listdir(td)]
            if len(candidates) != 1:
                raise RuntimeError(f'Salida inesperada de UnityPy: {candidates}')
            produced = candidates[0]
        shutil.copyfile(produced, bundle)
    print(f'OK: {total_changes} cambios aplicados en {bundle}')


if __name__ == '__main__':
    main()
