import numpy as np
import os
MODE = os.environ.get('MODE', 'design')      # design | static | lit_bypass | lit_oct
OUTPATH = os.environ.get('OUT', '/mnt/user-data/outputs/Pickle_Case_render_v017.png')
from PIL import Image, ImageDraw, ImageFilter
from scipy import ndimage as ndi

W, H = 1235, 1800
SS = 2  # supersampling pour des bords propres
w, h = W*SS, H*SS

def rrect_mask(x0, y0, x1, y1, r):
    m = Image.new('L', (w, h), 0)
    ImageDraw.Draw(m).rounded_rectangle([x0*SS, y0*SS, x1*SS-1, y1*SS-1], radius=r*SS, fill=255)
    return np.array(m).astype(np.float32)/255

# --- Géométrie issue du SVG ---
outer = rrect_mask(35, 0, 1200, 1800, 60.15)      # silhouette (extérieur du bevel DD5E5E)
inner = rrect_mask(63, 28, 1172, 1772, 32.15)     # face plate (intérieur du bevel)
R = 28*SS                                          # largeur du bevel

# --- Profil de bevel rond (quart de cercle) via distance euclidienne ---
d_in = ndi.distance_transform_edt(inner < 0.5)     # distance depuis la face plate vers l'extérieur
d_in = np.minimum(d_in, R)
s = d_in / R                                       # 0 = bord de la face, 1 = arête extérieure
# gradient direction (vers l'extérieur) depuis le champ de distance
gy, gx = np.gradient(ndi.gaussian_filter(d_in, 1.2))
gn = np.sqrt(gx**2 + gy**2) + 1e-6
ux, uy = gx/gn, gy/gn
nz = np.sqrt(np.clip(1 - s**2, 0, 1))
nx, ny = ux*s, uy*s
on_bevel = (inner < 0.5)
nx = np.where(on_bevel, nx, 0); ny = np.where(on_bevel, ny, 0); nz = np.where(on_bevel, nz, 1)

# --- Lumière : haut gauche à 45° (azimut) et 45° d'élévation ---
el = np.radians(45)
L = np.array([-np.cos(el)*np.sqrt(.5), -np.cos(el)*np.sqrt(.5), np.sin(el)])
ndl = nx*L[0] + ny*L[1] + nz*L[2]
flat = L[2]
diff = np.clip(ndl, 0, 1)
shade = 0.35 + 0.65*diff/flat*1.0                  # face plate = 1.0 de référence
shade = np.where(on_bevel, shade, 1.0)
# spéculaire doux (matière poudreuse -> large et faible)
Hh = L + np.array([0, 0, 1.0]); Hh /= np.linalg.norm(Hh)
spec = np.clip(nx*Hh[0] + ny*Hh[1] + nz*Hh[2], 0, 1)**22 * 0.22
spec = np.where(on_bevel, spec, 0)

# --- Texture plaquée (1 px mockup = 1/TEX_SCALE px source) ---
tex = Image.open('/mnt/user-data/uploads/cornichon_tileable_4k_sans_miroir_copy.png').convert('RGB')
TEX_SCALE = 0.4
tile = tex.crop((0, 0, 2048, 2048))
tw = int(2048*TEX_SCALE*SS)
tile = tile.resize((tw, tw), Image.LANCZOS)
tile = np.array(tile).astype(np.float32)/255
reps_y, reps_x = -(-h//tw)+1, -(-w//tw)+1
big = np.tile(tile, (reps_y, reps_x, 1))
ox, oy = int(0.2*tw), int(0.1*tw)
base = big[oy:oy+h, ox:ox+w]

# --- Grain poudreux très léger ---
rng = np.random.default_rng(7)
g1 = rng.normal(0, 1, (h, w)).astype(np.float32)
g1 = ndi.gaussian_filter(g1, 0.7*SS/2)
g1 /= g1.std()
g2 = ndi.gaussian_filter(rng.normal(0, 1, (h, w)).astype(np.float32), 2.2*SS/2); g2 /= g2.std()
grain = 0.022*g1 + 0.012*g2
col = base*(1 + grain[..., None]) 
col = col + (grain[..., None]*0.0)
# léger voile poudreux (désature/éclaircit très légèrement)
lum = col.mean(-1, keepdims=True)
col = col*0.96 + lum*0.04 + 0.012

# --- Éclairage ---
col = col*shade[..., None] + spec[..., None]*np.array([1, 1, .95])
# léger dégradé d'occlusion douce vers le bas-droite de la face (très subtil)
yy, xx = np.mgrid[0:h, 0:w].astype(np.float32)
grad = 1.0 + 0.035*((-(xx/w) - (yy/h)) + 1)
col = np.where(on_bevel[..., None], col, col*grad[..., None])
col = np.clip(col, 0, 1)


# --- Sérigraphie blanche : textes + logos ---
m = np.array(Image.open('/home/claude/texts_mask.png').convert('RGBA'))[...,3].astype(np.float32)/255
if m.shape != (h, w):
    m = np.array(Image.fromarray((m*255).astype(np.uint8)).resize((w, h), Image.LANCZOS)).astype(np.float32)/255
rng2 = np.random.default_rng(21)
def noise(sig, amp):
    n = ndi.gaussian_filter(rng2.normal(0,1,(h,w)).astype(np.float32), sig)
    return n/n.std()*amp
# 1) irrégularité : léger déplacement basse fréquence + bord rugueux
soft = ndi.gaussian_filter(m, 0.9*SS/2)
edge_n = noise(0.7*SS/2, 0.09) + noise(2.2*SS/2, 0.04)
ink_a = np.clip((soft + edge_n - 0.5)*5.0 + 0.5, 0, 1)      # bord légèrement rongé / irrégulier
# 2) densité d'encre : très léger voile + micro-trous
dens = 0.94 + noise(6*SS/2, 0.018) + noise(0.9*SS/2, 0.015)
pin = (noise(0.9*SS/2, 1.0) > 3.1).astype(np.float32)*0.35
ink_a = np.clip(ink_a*np.clip(dens,0,1)*(1-pin), 0, 1)

# --- Halo vert 194804 autour des lettres (5 px, dégradé -> transparent) ---
dist = ndi.distance_transform_edt(m < 0.5) / SS            # distance en px (résolution finale) à la lettre
t = np.clip(1 - dist/5.0, 0, 1)
halo_a = (t**1.6) * 0.85
halo_a = halo_a*(m < 0.5) + 0.85*(m >= 0.5)                # continu sous l'encre
halo_a = ndi.gaussian_filter(halo_a, 0.5*SS/2)
hcol = np.array([0x19, 0x48, 0x04], np.float32)/255
hcol = hcol[None,None,:]*shade[...,None]
col = col*(1-halo_a[...,None]) + hcol*halo_a[...,None]

# 3) épaisseur : mini relief de l'encre (surépaisseur de bord), éclairé depuis le haut gauche
if os.environ.get('SAVE_INK'):
    Image.fromarray((np.clip(ink_a,0,1)*255).astype(np.uint8)).resize((W, H), Image.BOX).save('/home/claude/build/ink_alpha.png')
hf = ndi.gaussian_filter(ink_a, 1.0*SS/2)
hy, hx = np.gradient(hf)
relief = -(hx*L[0] + hy*L[1])*SS*3.2           # >0 : arête exposée à la lumière
hi = np.clip(relief, 0, 1)*0.28; lo = np.clip(-relief, 0, 1)*0.22
# ombre portée quasi nulle (film très fin) : 0,6 px en bas à droite
sh = ndi.shift(ink_a, (0.6*SS, 0.6*SS), order=1)
sh = ndi.gaussian_filter(sh, 0.7*SS/2)*0.20*(1-ink_a)
col = col*(1 - sh[...,None])
paper = np.array([0.965, 0.965, 0.945], np.float32)
inkc = paper[None,None,:]*(0.97 + 0.03*grad[...,None])*(1 + 0.8*grain[...,None])
inkc = inkc*(1 - lo[...,None]) + hi[...,None]
col = col*(1-ink_a[...,None]) + inkc*ink_a[...,None]
# la texture du boîtier transparaît à peine à travers l'encre (film mince)
col = col + (base - base.mean(-1, keepdims=True)*0 - 0.5)*0.0
col = np.clip(col, 0, 1)



import gc
for _n in ['big','tile','g1','g2','dens','pin','edge_n','soft','hf','hy','hx','relief','hi','lo','sh','inkc','m','yy2','xx2','shade','spec','diff','ndl','nx','ny','nz','ux','uy','gn','gx','gy','d_in','s','base','grain','grad','lum','yy','xx']:
    globals().pop(_n, None)
gc.collect()
# ================= ÉCRAN PRESET + LEDs + SWITCH (découpes) =================
CX0, CX1, CY0, CY1 = 240*SS, 1030*SS, 890*SS, 1415*SS         # fenêtre de travail (économie mémoire)
ch, cw = CY1-CY0, CX1-CX0
def load_mask(name):
    im = Image.open(f'/home/claude/masks/{name}.png')
    a = im.split()[-1].crop((CX0*2, CY0*2, CX1*2, CY1*2)).resize((cw, ch), Image.BOX)   # masques rendus à 4x ; SS=2
    return np.array(a).astype(np.float32)/255
ring = np.clip(load_mask('m_Switch_3_cls-7') + load_mask('m_LEDs_cls-7') + load_mask('m_Presets_cls-7'), 0, 1)
screen = load_mask('m_Presets_cls-5')
Lxy = np.array([-np.sqrt(.5), -np.sqrt(.5)], np.float32)
yy, xx = np.mgrid[CY0:CY1, CX0:CX1].astype(np.float32)

import cv2
def place_premul(path, box):
    im = Image.open(path).convert('RGBA'); a = np.array(im).astype(np.float32)/255
    a[..., :3] *= a[..., 3:4]                                   # prémultiplié -> pas de franges colorées
    X0, Y0, X1, Y1 = [int(round(v*SS)) for v in box]
    r = cv2.resize(a, (X1-X0, Y1-Y0), interpolation=cv2.INTER_AREA)   # moyenne de surface : aucun ringing
    rgb = np.zeros((ch, cw, 3), np.float32); al = np.zeros((ch, cw), np.float32)
    ys0, xs0 = Y0-CY0, X0-CX0
    rgb[ys0:ys0+(Y1-Y0), xs0:xs0+(X1-X0)] = r[..., :3]
    al[ys0:ys0+(Y1-Y0), xs0:xs0+(X1-X0)] = r[..., 3]
    return np.clip(rgb, 0, 1), np.clip(al, 0, 1)

led_rgb = np.zeros((ch, cw, 3), np.float32); led_al = np.zeros((ch, cw), np.float32)
_LED_ON = '/mnt/user-data/uploads/LED_vert_1024x1024.png'; _LED_OFF = '/home/claude/LED_off.png'
_on_b = MODE in ('design', 'lit_bypass'); _on_o = (MODE == 'lit_oct')
for cx, _p in ((617.5, _LED_ON if _on_b else _LED_OFF),      # milieu : bypass
               (845.0, _LED_ON if _on_o else _LED_OFF)):     # droite : octave
    r_, a_ = place_premul(_p, (cx-26.5, 1330-26.5, cx+26.5, 1330+26.5))
    led_rgb += r_; led_al = np.maximum(led_al, a_)
sw_rgb, sw_al = place_premul('/mnt/user-data/uploads/Switch_Plat_chrome_trois_positions_milieu.png', (940.25, 1259.5, 1007.25, 1400.5))
if MODE != 'design':                                             # export : l'inverseur (3 images fournies) est dessiné par le plugin sur la découpe noire
    sw_rgb = sw_rgb*0; sw_al = sw_al*0

sub = col[CY0:CY1, CX0:CX1].copy()
led_foot = load_mask('m_LEDs_cls-2')
sw_foot = np.clip(load_mask('m_Switch_3_cls-4') + load_mask('m_Switch_3_cls-3'), 0, 1)
elem_union = np.clip(screen + led_foot + sw_foot, 0, 1)
hole0 = np.clip(ring + elem_union, 0, 1)
# découpe portée de 3 à 4 px : on ajoute 1 px sur le bord EXTÉRIEUR (les objets ne bougent pas)
d_out = ndi.distance_transform_edt(hole0 < 0.5)
ring = np.maximum(ring, np.clip(SS*1.0 + 1 - d_out, 0, 1)*(hole0 < 0.5))
hole = np.clip(ring + elem_union, 0, 1)
led_al = np.maximum(led_al, 0)*np.clip(led_foot*1.0 + 0, 0, 1)   # l'image LED reste dans son cercle
sub = sub*(1 - hole[..., None])                                  # 1) le "vide" : noir pur

# 2) écran : noir pur + reflet doux (plastique, roughness 0.2)
S = np.clip(screen*(1 - ring), 0, 1)
ys_, xs_ = np.where(screen > 0.5); sx0, sx1, sy0, sy1 = xs_.min(), xs_.max(), ys_.min(), ys_.max()
u = (np.arange(cw)[None, :] - sx0)/(sx1 - sx0); v = (np.arange(ch)[:, None] - sy0)/(sy1 - sy0)
diag = ((xx - yy)/SS)
sheen = 0.060*np.exp(-u*9.0)*np.exp(-v*1.3)
sheen = sheen + 0.030*np.exp(-((diag - (xs_.min()+CX0-(sy0+CY0))/SS - 40)/28.0)**2) + 0.016*np.exp(-((diag - (xs_.min()+CX0-(sy0+CY0))/SS - 120)/16.0)**2)
sheen = ndi.gaussian_filter(sheen*S, 1.2*SS/2)
screen_rgb = sheen[..., None]*np.array([0.93, 0.97, 0.93], np.float32)
phi = ndi.gaussian_filter(S, 1.4*SS)
gy_, gx_ = np.gradient(phi)
gn_ = np.sqrt(gx_**2 + gy_**2) + 1e-6
out_dot = -(gx_*Lxy[0] + gy_*Lxy[1])/gn_
d_s = ndi.distance_transform_edt(S > 0.5)
edge_s = np.exp(-((d_s - 0.5*SS)/(0.7*SS))**2) * np.clip(out_dot, 0, 1)**1.4 * (S > 0.5)
screen_rgb = screen_rgb + (0.45*edge_s)[..., None]*np.array([0.9, 0.95, 0.9], np.float32)
sub = sub + screen_rgb

# 3) LEDs et switch, puis anneaux A8FF00 (noir pur) par-dessus
sub = sub*(1 - led_al[..., None]) + led_rgb
sub = sub*(1 - sw_al[..., None]) + sw_rgb
sub = sub*(1 - ring[..., None])

# 4) highlights propres à la découpe (chanfrein du bord, côté éclairé)
phi2 = ndi.gaussian_filter(hole, 1.5*SS)
g2y, g2x = np.gradient(phi2)
g2n = np.sqrt(g2x**2 + g2y**2) + 1e-6
in_dot = (g2x*Lxy[0] + g2y*Lxy[1])/g2n
d_h = ndi.distance_transform_edt(hole > 0.5)
band_ = np.exp(-((d_h - 0.75*SS)/(0.65*SS))**2)*(hole > 0.5)
rim_br = band_*np.clip(in_dot, 0, 1)**1.1                       # chanfrein tourné vers la lumière (bas-droite du trou)
rim_tl = band_*np.clip(-in_dot, 0, 1)**1.0                      # arête du boîtier qui accroche la lumière (haut-gauche du trou)
# teinte des liserés de trous : verte, en rapport avec le boîtier autour (clair très pâle / sombre vers le fond du vide)
env = ndi.gaussian_filter(col[CY0:CY1, CX0:CX1], (3.0*SS, 3.0*SS, 0))          # couleur locale du boîtier (hors trous)
env_n = env/np.maximum(env.max(-1, keepdims=True), 1e-4)                        # teinte normalisée (canal max = 1)
I = np.clip(0.95*rim_tl + 0.85*rim_br, 0, 1)
depth_w = np.exp(-np.clip(d_h - 0.5*SS, 0, None)/(0.9*SS))                      # plus on plonge vers le vide, plus c'est sombre
k = np.clip((I - 0.20)/0.60, 0, 1)*depth_w
light = 0.72 + 0.28*env_n                                                       # blanc très légèrement verdi
dark = env_n*np.array([0.40, 0.55, 0.30], np.float32)                           # vert sombre (zones d'ombre)
rim_col = dark + (light - dark)*k[..., None]
sub = sub + rim_col*np.clip(I*1.12, 0, 1)[..., None]
col[CY0:CY1, CX0:CX1] = np.clip(sub, 0, 1)


# ---- ombre portée très légère des LEDs (10 px), même traitement que les autres éléments ----
_m = np.clip(led_foot, 0, 1)
_Ls = 10*SS; _d = np.sqrt(.5)
_sweep = np.zeros_like(_m)
for _t in np.linspace(0, _Ls, 14):
    _sweep = np.maximum(_sweep, ndi.shift(_m, (_d*_t, _d*_t), order=1)*(1 - 0.50*_t/_Ls))
_cast = np.clip(ndi.gaussian_filter(_sweep, (0.30*10 + 1.5)*SS)*1.35, 0, 1)*0.58        # très léger
_cast = _cast*(1 - np.clip(hole, 0, 1))                                                  # visible seulement sur le boîtier, sous la découpe
_blk = col[CY0:CY1, CX0:CX1]
col[CY0:CY1, CX0:CX1] = _blk*(1 - _cast[..., None]*np.array([1.0, 0.90, 1.0], np.float32))
del _m, _sweep, _cast, _blk

# ---- halo vert diffus de la LED allumée (bypass, x = 617.5) : lumière qui se répand sur le boîtier ----
for _gcx in ([617.5] if _on_b else []) + ([845.0] if _on_o else []):
  GX0, GX1, GY0, GY1 = int((_gcx-140)*SS), int((_gcx+140)*SS), int((1330-140)*SS), int((1330+140)*SS)
  gy_, gx_ = np.mgrid[GY0:GY1, GX0:GX1].astype(np.float32)
  gd = np.hypot(gx_ - _gcx*SS, gy_ - 1330*SS)/SS                                    # distance en px mockup
  g = 0.95*np.exp(-(gd/32.0)**2) + 0.42*np.exp(-(gd/66.0)**2)                        # coeur serré + large halo diffus
  g = g*np.clip((136 - gd)/60.0, 0, 1)                                               # fondu à zéro avant le bord de fenêtre
  g_hole = np.zeros_like(g)                                                          # pas de halo dans les découpes (noir pur)
  oy0, oy1 = max(GY0, CY0), min(GY1, CY1)
  g_hole[oy0-GY0:oy1-GY0, :] = hole[oy0-CY0:oy1-CY0, GX0-CX0:GX1-CX0]
  g = g*(1 - np.clip(g_hole, 0, 1))
  glow_col = np.array([0.55, 1.0, 0.28], np.float32)
  blk = col[GY0:GY1, GX0:GX1]
  col[GY0:GY1, GX0:GX1] = np.clip(1 - (1 - blk)*(1 - (g[..., None]*glow_col)*1.0), 0, 1)    # mélange "screen"
  del gy_, gx_, gd, g, g_hole, blk

# ================= KNOBS + FOOTSWITCH (ombre portée + occlusion) =================
def element(path, box, height_px, ao_sigma_px, crop_box=None, cast_strength=0.69, draw=True):
    """Pose une image sur le boîtier : AO + ombre de contact + ombre portée (lumière haut-gauche 45°), puis l'objet."""
    im = Image.open(path).convert('RGBA')
    if crop_box: im = im.crop(crop_box)
    a = np.array(im).astype(np.float32)/255
    a[..., :3] *= a[..., 3:4]                                    # prémultiplié
    X0, Y0, X1, Y1 = [int(round(v*SS)) for v in box]
    pad = int((height_px + 4*ao_sigma_px + 30)*SS)
    wx0, wy0, wx1, wy1 = max(X0-pad, 0), max(Y0-pad, 0), min(X1+pad, w), min(Y1+pad, h)
    r = cv2.resize(a, (X1-X0, Y1-Y0), interpolation=cv2.INTER_AREA)
    win_rgb = np.zeros((wy1-wy0, wx1-wx0, 3), np.float32); win_a = np.zeros((wy1-wy0, wx1-wx0), np.float32)
    win_rgb[Y0-wy0:Y1-wy0, X0-wx0:X1-wx0] = r[..., :3]; win_a[Y0-wy0:Y1-wy0, X0-wx0:X1-wx0] = r[..., 3]
    m = np.clip(win_a, 0, 1)
    d = np.array([np.sqrt(.5), np.sqrt(.5)], np.float32)         # direction de l'ombre : bas-droite (lumière haut-gauche)
    Ls = height_px*SS
    # ombre portée : balayage de la silhouette le long de la direction, plus dense près de la base
    sweep = np.zeros_like(m)
    for t in np.linspace(0, Ls, 14):
        sweep = np.maximum(sweep, ndi.shift(m, (d[1]*t, d[0]*t), order=1)*(1 - 0.50*t/max(Ls, 1)))
    cast = np.clip(ndi.gaussian_filter(sweep, (0.30*height_px + 1.5)*SS)*1.35, 0, 1)*cast_strength
    # ombre de contact : serrée, légèrement décalée
    contact = np.clip(ndi.gaussian_filter(ndi.shift(m, (1.2*SS, 1.2*SS), order=1), 1.6*SS)*1.5, 0, 1)*0.60
    # occlusion ambiante : halo doux tout autour de la base
    ao = np.clip(ndi.gaussian_filter(m, ao_sigma_px*SS)*1.25, 0, 1)*0.32
    sh = 1 - (1 - cast)*(1 - contact)*(1 - ao)
    sub_ = col[wy0:wy1, wx0:wx1]
    k = np.array([1.0, 0.90, 1.0], np.float32)                   # l'ombre garde un peu de vert (multiplicatif)
    sub_ = sub_*(1 - sh[..., None]*k)
    if draw:
        sub_ = sub_*(1 - win_a[..., None]) + win_rgb             # l'objet par-dessus (prémultiplié) ; en export, les potards sont dessinés par le plugin
    col[wy0:wy1, wx0:wx1] = np.clip(sub_, 0, 1)

def knob(path, cx, cy, r, height_px):   # ombre d'origine (v010) : cast 0.60
    half = r*800/792.0                                          # le disque de l'image occupe 792 px sur 800
    element(path, (cx-half, cy-half, cx+half, cy+half), height_px, ao_sigma_px=max(4, 0.07*r), cast_strength=0.60, draw=(MODE == 'design'))

PICKLE = '/mnt/user-data/uploads/Pickle.png' if MODE != 'static' else '/home/claude/sprites/knob_ring_body_800.png'
SCOOP = '/mnt/user-data/uploads/Pickle_Scoop.png' if MODE != 'static' else '/home/claude/sprites/knob_plain_body_800.png'
knob(PICKLE, 326.25, 276, 130, 30)
knob(PICKLE, 908.75, 276, 130, 30)
knob(PICKLE, 617.5, 566, 95, 22)
knob(SCOOP, 326.25, 654, 65, 15)
knob(SCOOP, 908.75, 654, 65, 15)
# footswitch hexagonal : boîte du polygone du mockup (502.02..733.06 x 1430..1630)
element('/mnt/user-data/uploads/Bouton-poussoir_metallique_hexagonal.png', (502.02, 1430, 733.06, 1630), 24, 8,
        crop_box=(1, 0, 821, 728))

case = np.dstack([col, outer])

# --- Jacks ---
jack = Image.open('/mnt/user-data/uploads/Jack_H1_Metal.png').convert('RGBA').crop((45, 79, 560, 188))
LEN, DEP = 210*SS, 35*SS               # rectangle 60001B (210 x 35)
sc = LEN/jack.width                    # on cale la longueur sur 210 -> profondeur dépasse sous le boîtier
j = jack.resize((LEN, int(round(jack.height*sc))), Image.LANCZOS)
jl = j.rotate(90, expand=True)         # rondelle vers la gauche
jr = j.rotate(-90, expand=True)        # rondelle vers la droite

canvas = Image.new('RGBA', (w, h), (0, 0, 0, 0))
cy = 940*SS
canvas.alpha_composite(jl, (0, cy - jl.height//2))                 # bord extérieur à x=0
canvas.alpha_composite(jr, (W*SS - jr.width, cy - jr.height//2))   # bord extérieur à x=1235
# les jacks sont sous le boîtier (rien de plus : pas d'ombre, pas d'occlusion)
cs = Image.fromarray((case*255).astype(np.uint8), 'RGBA')
canvas.alpha_composite(cs)
out = canvas.resize((W, H), Image.LANCZOS)
out.save(OUTPATH)
print(out.size, out.mode, jl.size)
