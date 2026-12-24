#!/usr/bin/env python3
"""Desactiva FogEnable en todos los tramos horarios de todos los
BattleRenderSettings del bundle gamesettings (evita velos de niebla en Android).
Uso: python3 patch/fix_battle_fog.py [ruta_bundle]"""
import sys, os, shutil, tempfile, UnityPy

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), 'data', 'gamesettings')
env = UnityPy.load(path)
changed_assets = 0
cleared = 0
settings = 0
for o in env.objects:
    if o.type.name != 'MonoBehaviour':
        continue
    try:
        nm = o.read().m_Name
    except Exception:
        continue
    if not nm.startswith('BattleRenderSettings'):
        continue
    tt = o.read_typetree()
    dirty = False
    settings += 1
    for tod in ('Morning', 'Daytime', 'Evening', 'Night', 'Midnight'):
        sec = tt.get(tod)
        if isinstance(sec, dict) and 'FogEnable' in sec and sec['FogEnable']:
            sec['FogEnable'] = 0
            cleared += 1
            dirty = True
    if dirty:
        o.save_typetree(tt)
        changed_assets += 1
with tempfile.TemporaryDirectory() as td:
    env.save(pack='original', out_path=td)
    produced = os.path.join(td, os.path.basename(path))
    shutil.copyfile(produced, path)
print(f'BattleRenderSettings={settings} modificados={changed_assets} FogEnable->0={cleared}')
