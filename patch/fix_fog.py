#!/usr/bin/env python3
"""Desactiva FogEnable y el desenfoque (Blurry) en todos los tramos horarios de
todos los RenderSettings (batalla, campo/rutas/ciudades, cuevas, salas,
gimnasios, bosque, subterráneo, etc.) del bundle gamesettings.
Uso: python3 patch/fix_fog.py [ruta_bundle]"""
import sys, os, shutil, tempfile, UnityPy

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), 'data', 'gamesettings')
env = UnityPy.load(path)
changed_assets = 0
cleared = 0
blurred = 0
settings = 0
battle = 0
for o in env.objects:
    if o.type.name != 'MonoBehaviour':
        continue
    try:
        nm = o.read().m_Name
    except Exception:
        continue
    tt = o.read_typetree()
    dirty = False
    if not isinstance(tt, dict):
        continue
    has_fog = False
    for tod in ('Morning', 'Daytime', 'Evening', 'Night', 'Midnight'):
        sec = tt.get(tod)
        if isinstance(sec, dict) and 'FogEnable' in sec:
            has_fog = True
            if sec['FogEnable']:
                sec['FogEnable'] = 0
                cleared += 1
                dirty = True
            if sec.get('Blurry'):
                sec['Blurry'] = 0.0
                blurred += 1
                dirty = True
    if not has_fog:
        continue
    settings += 1
    if nm.startswith('BattleRenderSettings'):
        battle += 1
    if dirty:
        o.save_typetree(tt)
        changed_assets += 1
with tempfile.TemporaryDirectory() as td:
    env.save(pack='original', out_path=td)
    produced = os.path.join(td, os.path.basename(path))
    shutil.copyfile(produced, path)
print(f'RenderSettings={settings} (batalla={battle}) modificados={changed_assets} FogEnable->0={cleared} Blurry->0={blurred}')
