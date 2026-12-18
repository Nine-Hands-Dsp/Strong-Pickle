import numpy as np, cv2, json, os, math
from PIL import Image
from scipy import ndimage as ndi

W, H = 1235, 1800
ROOT = '/home/claude/export/Strong-Pickle_UI_Integration'
import shutil as _sh
_sh.rmtree(ROOT, ignore_errors=True)
for d in ('assets', 'assets/knobs', 'assets/switch', 'assets/leds', 'assets/pickle', 'preview', 'source'):
    os.makedirs(f'{ROOT}/{d}', exist_ok=True)

def load(p): return np.array(Image.open(p).convert('RGBA')).astype(np.float32)/255
def save(a, p):
    Image.fromarray((np.clip(a, 0, 1)*255 + 0.5).astype(np.uint8), 'RGBA').save(p, optimize=True)

static = load('/home/claude/build/render_static.png')
save(static, f'{ROOT}/assets/background.png')

# ---------- pose d'une image dans une fenêtre (même géométrie / même rééchantillonnage que le rendu) ----------
def lanczos_down2(prem):
    out = np.zeros((prem.shape[0]//2, prem.shape[1]//2, 4), np.float32)
    for c in range(4):
        out[..., c] = np.array(Image.fromarray(prem[..., c]).resize((prem.shape[1]//2, prem.shape[0]//2), Image.LANCZOS))
    return out
def unprem(prem):
    a = prem[..., 3:4]; rgb = np.where(a > 1e-4, prem[..., :3]/np.maximum(a, 1e-4), 0)
    return np.dstack([np.clip(rgb, 0, 1), np.clip(a[..., 0], 0, 1)])
def over(base, spr, x0, y0):
    h, w = spr.shape[:2]; reg = base[y0:y0+h, x0:x0+w]
    a = spr[..., 3:4]; base[y0:y0+h, x0:x0+w] = np.dstack([reg[..., :3]*(1-a) + spr[..., :3]*a, np.maximum(reg[..., 3], spr[..., 3])])
def place_window(img_rgba, box, win):
    """img_rgba float RGBA (non prémultiplié) ; box (x0,y0,x1,y1) px mockup ; win (wx0,wy0,ww,wh) ; retourne RGBA non prémultiplié à la résolution finale."""
    SS = 2
    X0, Y0, X1, Y1 = [int(round(v*SS)) for v in box]
    prem = img_rgba.copy(); prem[..., :3] *= prem[..., 3:4]
    r = cv2.resize(prem, (X1-X0, Y1-Y0), interpolation=cv2.INTER_AREA)
    wx0, wy0, ww, wh = win
    cv = np.zeros((wh*SS, ww*SS, 4), np.float32)
    ox, oy = X0 - wx0*SS, Y0 - wy0*SS
    cv[oy:oy+(Y1-Y0), ox:ox+(X1-X0)] = r
    return unprem(lanczos_down2(cv))

meta = {'canvas_px': [W, H], 'unit_note': 'points = pixels / 2 (repere 617.5 x 900 comme Layout.h)', 'knobs': {}, 'switch': {}, 'leds': {}}

# ---------- potards : jeux de calques Knobsmith fournis (pile : couronne, centre = TOURNENT ; reflet = FIXE masqué ; indicateur = TOURNE) ----------
import shutil, re
SETS = {'pickle': '/home/claude/new/knob', 'scoop': '/home/claude/new/knob_sc'}
for key, src in SETS.items():
    dst = f'{ROOT}/assets/knobs/{key}_set'; os.makedirs(dst, exist_ok=True)
    for sub in ('calques', 'juce'):
        shutil.copytree(f'{src}/{sub}', f'{dst}/{sub}', dirs_exist_ok=True)
    for f in ('potard.json', 'potard.knob', 'planche.png', 'planche.json', 'apercu.png', 'verification_0_37_90.png', 'filmstrip_128x256@2x.png'):
        shutil.copy(f'{src}/{f}', f'{dst}/{f}')
    # copie « préfixée » pour éviter les collisions de noms dans BinaryData (les deux jeux ont les mêmes noms de fichiers)
    pdir = f'{ROOT}/assets/knobs/juce_prefixed'; os.makedirs(pdir, exist_ok=True)
    for n in ('couronne', 'centre', 'reflet', 'indicateur', 'filmstrip'):
        shutil.copy(f'{src}/juce/{n}.png', f'{pdir}/{key}_{n}.png')
    hdr = open(f'{src}/juce/Knobsmith_JUCE.h', encoding='utf-8', newline='').read()
    for n in ('couronne', 'centre', 'reflet', 'indicateur', 'filmstrip'):
        hdr = hdr.replace(f'BinaryData::{n}_png', f'BinaryData::{key}_{n}_png')
    open(f'{pdir}/Knobsmith_JUCE_{key}.h', 'w', encoding='utf-8', newline='').write(hdr)

def knob_composite(set_key, deg):
    """Composite 800x800 d'un potard à l'angle deg (sens horaire, 0 = midi) selon REGLES_INTEGRATION.txt."""
    d = f'{SETS[set_key]}/calques'
    co, ce, rf, ind = [load(f'{d}/{n}.png') for n in ('0_couronne', '1_centre', '2_reflet', '3_indicateur')]
    def rot(img):
        if abs(deg) < 1e-9: return img
        M = cv2.getRotationMatrix2D((399.5, 399.5), -deg, 1.0)
        prem = img.copy(); prem[..., :3] *= prem[..., 3:4]
        return unprem(cv2.warpAffine(prem, M, (800, 800), flags=cv2.INTER_CUBIC, borderValue=(0, 0, 0, 0)))
    def ov(base, top):
        ta, ba = top[..., 3:4], base[..., 3:4]; ao = ta + ba*(1 - ta)
        rgb = np.where(ao > 1e-6, (top[..., :3]*ta + base[..., :3]*ba*(1 - ta))/np.maximum(ao, 1e-6), 0)
        return np.concatenate([rgb, ao], -1)
    co_r, ce_r, ind_r = rot(co), rot(ce), rot(ind)
    rf_m = rf.copy(); rf_m[..., 3] = rf[..., 3]*np.maximum(co_r[..., 3], ce_r[..., 3])   # reflet masqué : alpha x alpha (couronne + centre tournés)
    return ov(ov(ov(co_r, ce_r), rf_m), ind_r)

knobs = [('loudness', 326.25, 276.0, 130, 'pickle'), ('sustain', 908.75, 276.0, 130, 'pickle'),
         ('filter', 617.5, 566.0, 95, 'pickle'), ('scoop', 326.25, 654.0, 65, 'scoop'), ('crunch', 908.75, 654.0, 65, 'scoop')]
for name, cx, cy, r, key in knobs:
    half = r*800/792.0
    meta['knobs'][name] = {'set': key, 'center_px': [cx, cy], 'cap_radius_px': r,
                           'draw_rect_px': [round(cx-half, 3), round(cy-half, 3), round(2*half, 3), round(2*half, 3)],
                           'draw_rect_pt': [round((cx-half)/2, 3), round((cy-half)/2, 3), round(half, 3), round(half, 3)],
                           'pivot_px': [cx, cy]}
def draw_knobs(img, angles):
    for name, cx, cy, r, key in knobs:
        half = r*800/792.0; S = int(math.ceil(2*half)) + 4
        wx0, wy0 = int(math.floor(cx - S/2)), int(math.floor(cy - S/2))
        spr = place_window(knob_composite(key, angles.get(name, 0.0)), (cx-half, cy-half, cx+half, cy+half), (wx0, wy0, S, S))
        over(img, spr, wx0, wy0)

# ---------- inverseur OCTAVE : 3 images fournies (haut / milieu / bas), posées à l'identique ----------
SW_BOX = (940.25, 1259.5, 1007.25, 1400.5); SW_WIN = (937, 1256, 74, 148)
lever = {}
for pos, fn in (('top', 'haut'), ('mid', 'milieu_1'), ('bottom', 'bas')):
    img = load(f'/mnt/user-data/uploads/Switch_Plat_chrome_trois_positions_{fn}.png')
    spr = place_window(img, SW_BOX, SW_WIN); lever[pos] = spr
    save(spr, f'{ROOT}/assets/switch/octave_switch_{pos}.png')
meta['switch'] = {'center_px': [973.75, 1330.0], 'image_box_px': list(SW_BOX), 'sprite_origin_px': [SW_WIN[0], SW_WIN[1]],
                  'sprite_size_px': [SW_WIN[2], SW_WIN[3]], 'positions': {'top': 'FAT', 'mid': 'off', 'bottom': 'BRIGHT'}}

# ---------- LED allumées : surcalque exact (lentille + halo) dérivé de la différence "allumée - statique" ----------
def derive_overlay(lit_path, win):
    wx0, wy0, ww, wh = win
    U = static[wy0:wy0+wh, wx0:wx0+ww, :3]; Lt = load(lit_path)[wy0:wy0+wh, wx0:wx0+ww, :3]
    d = Lt - U
    dec = (d < -1.5/255).any(-1)
    need = np.clip(d/np.maximum(1 - U, 1e-4), 0, 1).max(-1)
    a = np.where(dec, 1.0, need)
    a = np.round(a*255)/255; a[(a < 1/255) & ~dec] = 0
    C = np.where(a[..., None] > 0, U + d/np.maximum(a[..., None], 1/255), 0)
    C = np.where(dec[..., None], Lt, C)
    return np.dstack([np.clip(C, 0, 1), a])
LED_WIN_B = (477, 1190, 280, 280); LED_WIN_O = (705, 1190, 280, 280)
ov_b = derive_overlay('/home/claude/build/render_lit_bypass.png', LED_WIN_B)
ov_o = derive_overlay('/home/claude/build/render_lit_oct.png', LED_WIN_O)
save(ov_b, f'{ROOT}/assets/leds/led_bypass_on_glow.png'); save(ov_o, f'{ROOT}/assets/leds/led_octave_on_glow.png')
meta['leds'] = {'bypass': {'center_px': [617.5, 1330.0], 'lens_radius_px': 26.5, 'visible_radius_px': 25.0, 'overlay_origin_px': [LED_WIN_B[0], LED_WIN_B[1]], 'overlay_size_px': [280, 280]},
                'octave': {'center_px': [845.0, 1330.0], 'lens_radius_px': 26.5, 'visible_radius_px': 25.0, 'overlay_origin_px': [LED_WIN_O[0], LED_WIN_O[1]], 'overlay_size_px': [280, 280]}}

# ---------- PICKLE allumé (proposition) ----------
ink = np.array(Image.open('/home/claude/build/ink_alpha.png')).astype(np.float32)/255
PX0, PY0, PW, PH = 300, 1055, 640, 215                          # fenêtre PICKLE (hors "FAT" qui commence à x=949)
sub = ink[PY0:PY0+PH, PX0:PX0+PW].copy()
sub[:int(1066-PY0), :] = 0                                       # retire "STRONG" (lignes 1025-1060)
ys, xs = np.where(sub > 0.3); bx0, bx1, by0, by1 = xs.min()+PX0, xs.max()+PX0, ys.min()+PY0, ys.max()+PY0
glow = ndi.gaussian_filter(sub, 9.0)*1.6
a_fill = np.clip(sub*0.97, 0, 1); a_glow = np.clip(glow*0.55, 0, 0.7)
a = 1 - (1 - a_fill)*(1 - a_glow)
col_g = np.array([0.50, 1.0, 0.26], np.float32)
pg = np.dstack([np.broadcast_to(col_g, (PH, PW, 3)), a])
save(pg, f'{ROOT}/assets/pickle/pickle_glow_green.png')
meta['pickle'] = {'ink_bbox_px': [int(bx0), int(by0), int(bx1-bx0+1), int(by1-by0+1)], 'overlay_origin_px': [PX0, PY0], 'overlay_size_px': [PW, PH]}

# ---------- aperçus assemblés + contrôle de fidélité ----------
def over(base, spr, x0, y0):
    h, w = spr.shape[:2]; reg = base[y0:y0+h, x0:x0+w]
    a = spr[..., 3:4]; base[y0:y0+h, x0:x0+w] = np.dstack([reg[..., :3]*(1-a) + spr[..., :3]*a, np.maximum(reg[..., 3], spr[..., 3])])
def assemble(angles, lever_pos, bypass_on, oct_on, pickle_on):
    img = static.copy()
    draw_knobs(img, angles)
    over(img, lever[lever_pos], SW_WIN[0], SW_WIN[1])
    if bypass_on: over(img, ov_b, LED_WIN_B[0], LED_WIN_B[1])
    if oct_on: over(img, ov_o, LED_WIN_O[0], LED_WIN_O[1])
    if pickle_on: over(img, pg, PX0, PY0)
    return img
default = assemble({}, 'mid', True, False, False)
ref = load('/home/claude/build/render_design.png')
diff = np.abs(default[..., :3] - ref[..., :3])
print('CONTROLE assemblage (etat design) : ecart moyen %.5f  max %.4f  px>3/255: %d' % (diff.mean(), diff.max(), int((diff.max(-1) > 3/255).sum())))
bgp = lambda im: Image.fromarray((np.clip(im, 0, 1)*255).astype(np.uint8), 'RGBA')
def flat(im, path):
    b = Image.new('RGBA', (W, H), (38, 40, 48, 255)); b.alpha_composite(bgp(im)); b.convert('RGB').save(path, optimize=True)
flat(default, f'{ROOT}/preview/preview_default_state.png')
active = assemble({'loudness': 62, 'sustain': -48, 'filter': 105, 'scoop': -135, 'crunch': 135}, 'top', True, True, True)
flat(active, f'{ROOT}/preview/preview_active_states_example.png')
flat(static, f'{ROOT}/preview/preview_background_only.png')
shutil.copy('/home/claude/build/render_design.png', f'{ROOT}/preview/render_validated_v017.png')
json.dump(meta, open(f'{ROOT}/layout_meta.json', 'w'), indent=1)
print('ok', meta['pickle'])
