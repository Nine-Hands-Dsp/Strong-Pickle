# STRONG PICKLE (NINE HANDS | DSP) - notice PDF bilingue (anglais puis francais), illustree avec le rendu reel du plugin.
# Usage : python3 tools/manual.py [<dossier des captures (tools/render)>] <fichier PDF de sortie>
#   avec captures : recompose les images et les copie dans tools/manual_assets/ ;
#   sans captures : reprend les images composees de tools/manual_assets/ (extraites de la notice precedente).
import os, sys, json
import numpy as np, cv2
from PIL import Image, ImageDraw, ImageFont
from reportlab.lib.pagesizes import A4
from reportlab.lib.units import mm
from reportlab.lib import colors
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.enums import TA_CENTER
from reportlab.platypus import (BaseDocTemplate, PageTemplate, NextPageTemplate, Frame, Paragraph, Spacer, Image as RLImage,
                                Table, TableStyle, PageBreak, CondPageBreak, KeepTogether)
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SHOTS = sys.argv[1] if len(sys.argv) > 2 else None
OUT = sys.argv[-1]
VERSION = "2.4.0"
TMP = os.path.dirname(os.path.abspath(OUT))
FONTS = os.path.join(ROOT, "assets", "fonts")

for n, f in (("Pop", "Poppins-Regular"), ("PopL", "Poppins-Light"), ("PopM", "Poppins-Medium"), ("PopB", "Poppins-Bold"),
             ("Title", "BarlowCondensed-ExtraBold")):
    pdfmetrics.registerFont(TTFont(n, os.path.join(FONTS, f + ".ttf")))

ACC = colors.HexColor("#3E9A2E"); ACC_L = colors.HexColor("#8EDB6C")      # vert de la pedale / PICKLE allume
DARK = colors.HexColor("#17201A"); GREY = colors.HexColor("#5F6A62"); LIGHT = colors.HexColor("#EEF3E8")
LAY = json.load(open(os.path.join(ROOT, "tools", "layout.json")))
import subprocess
LOGO_PNG = os.path.join(os.path.dirname(os.path.abspath(OUT)), "nine_hands_logo_blanc.png")
subprocess.run(["rsvg-convert", "-w", "1200", os.path.join(ROOT, "NineHandsLogo.svg"), "-o", LOGO_PNG], check=True)

ASSETS = os.path.join(ROOT, "tools", "manual_assets")
NAMES = ["pickle_annotated.png", "pickle_switches.png", "pickle_onoff.png", "pickle_bar.png", "pickle_octave_sw.png", "pickle_cover_cutout.png"]
if SHOTS:
    def shot(name): return Image.open(os.path.join(SHOTS, name)).convert("RGB")
    src = shot("pickle_status.png")
    k = src.height / 900.0                          # repere du plugin v1.5 : 617,5 x 900 unites (fond 1235 x 1800 / 2)

    # ---------- capture annotee ----------
    kn, tg = LAY["knobs"], LAY["toggles"]
    st_, pr_ = LAY["status"], LAY["preset"]
    BAR = (st_[0], st_[1], st_[2], st_[3])   # v1.9 : ecran noir du design (barre de presets et ligne d'etat au meme endroit)
    marks = [  # numero, x, y (unites du plugin)
        (1, kn[0][0] - 70, kn[0][1] - 62), (2, kn[1][0] + 70, kn[1][1] - 62), (3, kn[2][0], kn[2][1] - 58),
        (4, tg[0][0] + 46, tg[0][1] - 22), (5, tg[1][0] - 46, tg[1][1] - 22), (6, tg[2][0] + 48, tg[2][1] + 10),
        (7, BAR[0] + 4, BAR[1] - 18), (8, LAY["pickle"][0] + 34, LAY["pickle"][1] + 46),
        (9, LAY["led"][0] - 30, LAY["led"][1]), (10, LAY["fs"][0] + 70, LAY["fs"][1]),
        (11, 40, LAY["jackY"] - 50), (12, 577, LAY["jackY"] - 50), (13, LAY["voice"][0] + 36, LAY["voice"][1]),
        (14, LAY["octave"][0] + 34, LAY["octave"][1] + 34), (15, LAY["octLed"][0], LAY["octLed"][1] - 26)]
    ann = src.copy(); dr = ImageDraw.Draw(ann)
    fnt = ImageFont.truetype(os.path.join(FONTS, "Poppins-Bold.ttf"), 34)
    for n, x, y in marks:
        cx, cy, r = x * k, y * k, 27
        dr.ellipse((cx - r, cy - r, cx + r, cy + r), fill=(255, 255, 255), outline=(62, 154, 46), width=5)
        dr.text((cx, cy + 1), str(n), font=fnt, fill=(20, 32, 22), anchor="mm")
    annotated = os.path.join(TMP, "pickle_annotated.png"); ann.save(annotated)

    def crop_u(im, box): return im.crop(tuple(int(v * k) for v in box))
    gap = 18
    def strip(parts, path):
        s = Image.new("RGB", (sum(p.width for p in parts) + gap * (len(parts) - 1), max(p.height for p in parts)), (255, 255, 255))
        x = 0
        for p in parts: s.paste(p, (x, 0)); x += p.width + gap
        s.save(path); return path

    # petits potards : tous au repos, CRUNCH a 0, puis CLIP a 40 %
    box_sw = (115, 272, 505, 436)
    sw_img = strip([crop_u(shot(n), box_sw) for n in ("pickle_status.png", "pickle_crunch.png", "pickle_voice2.png")], os.path.join(TMP, "pickle_switches.png"))
    # effet actif / bypass : PICKLE vert + LED vertes
    box_on = (150, 508, 456, 704)
    on_img = strip([crop_u(shot("pickle_bypass.png"), box_on), crop_u(src, box_on)], os.path.join(TMP, "pickle_onoff.png"))
    # ecran + barre de presets
    box_bar = (BAR[0] - 8, BAR[1] - 8, BAR[0] + BAR[2] + 8, BAR[1] + BAR[3] + 8)
    bar_img = strip([crop_u(shot("pickle_bypass.png"), box_bar), crop_u(src, box_bar)], os.path.join(TMP, "pickle_bar.png"))
    # inverseurs : VOICE 1 et 2, puis OCTAVE au milieu (off), en haut (Fat), en bas (Bright)
    vx, vy = LAY["voice"]
    box_vo = (vx - 80, vy - 67, vx + 34, vy + 67)
    ox, oy = LAY["octave"]
    box_oc = (ox - 86, oy - 67, ox + 98, oy + 67)
    oc_img = strip([crop_u(src, box_vo), crop_u(shot("pickle_voice2.png"), box_vo), crop_u(src, box_oc), crop_u(shot("pickle_octave.png"), box_oc), crop_u(shot("pickle_octave_bright.png"), box_oc)], os.path.join(TMP, "pickle_octave_sw.png"))

    # ---------- couverture : pedale detouree avec le canal alpha du fond (boitier + jacks), reflet au sol, halo vert tres doux ----------
    bg_a = Image.open(os.path.join(ROOT, "background.png")).split()[3].resize(src.size, Image.LANCZOS)
    msk = np.asarray(bg_a)
    cut = Image.new("RGBA", src.size, (0, 0, 0, 0)); cut.paste(src, (0, 0), Image.fromarray(msk))
    cut = cut.crop(cut.getbbox())
    cw, ch = cut.size
    pad = int(cw * 0.16)
    canvas = Image.new("RGBA", (cw + 2 * pad, int(ch * 1.30) + pad), (0, 0, 0, 255))
    yy, xx = np.mgrid[0:canvas.height, 0:canvas.width].astype(np.float64)
    gcx, gcy = canvas.width / 2, pad + ch * 0.45
    glow = np.exp(-(((xx - gcx) / (cw * 0.62)) ** 2 + ((yy - gcy) / (ch * 0.48)) ** 2)) * 30
    edge = np.clip(np.minimum.reduce([xx, canvas.width - 1 - xx, yy, canvas.height - 1 - yy]) / (pad * 0.9), 0, 1)
    glow *= edge ** 2
    halo = np.dstack([glow * 0.35, glow * 0.95, glow * 0.30, np.full_like(glow, 255)]).astype(np.uint8)
    canvas = Image.alpha_composite(canvas, Image.fromarray(halo, "RGBA"))
    refl = cut.transpose(Image.FLIP_TOP_BOTTOM)
    ra = np.array(refl).astype(np.float64)
    fade = np.clip(1 - np.arange(refl.height) / (refl.height * 0.22), 0, 1) ** 1.6 * 0.22
    ra[..., 3] *= fade[:, None]
    canvas.alpha_composite(Image.fromarray(ra.astype(np.uint8), "RGBA"), (pad, pad + ch + 6))
    canvas.alpha_composite(cut, (pad, pad))
    canvas = canvas.crop((0, 0, canvas.width, pad + int(ch * 1.20)))
    cover = os.path.join(TMP, "pickle_cover_cutout.png"); canvas.convert("RGB").save(cover)
    import shutil
    os.makedirs(ASSETS, exist_ok=True)
    for n in NAMES: shutil.copy(os.path.join(TMP, n), os.path.join(ASSETS, n))
else:
    annotated, sw_img, on_img, bar_img, oc_img, cover = [os.path.join(ASSETS, n) for n in NAMES]

def img(path, width):
    im = Image.open(path); h = width * im.height / im.width
    return RLImage(path, width=width, height=h)

# ---------- styles ----------
st = {
    "h1": ParagraphStyle("h1", fontName="PopB", fontSize=20, leading=24, textColor=ACC, spaceAfter=8, spaceBefore=4, keepWithNext=1),
    "h2": ParagraphStyle("h2", fontName="PopM", fontSize=13, leading=17, textColor=DARK, spaceAfter=4, spaceBefore=10, keepWithNext=1),
    "p": ParagraphStyle("p", fontName="Pop", fontSize=9.6, leading=14, textColor=DARK, spaceAfter=5),
    "tip": ParagraphStyle("tip", fontName="Pop", fontSize=9.0, leading=12.4, textColor=DARK, spaceAfter=3),
    "small": ParagraphStyle("small", fontName="Pop", fontSize=8.2, leading=11.5, textColor=GREY),
    "cell": ParagraphStyle("cell", fontName="Pop", fontSize=8.4, leading=11, textColor=DARK),
    "cellb": ParagraphStyle("cellb", fontName="PopM", fontSize=8.4, leading=11, textColor=DARK),
    "cells": ParagraphStyle("cells", fontName="Pop", fontSize=7.6, leading=9.6, textColor=DARK),
    "cellbs": ParagraphStyle("cellbs", fontName="PopM", fontSize=7.6, leading=9.6, textColor=DARK),
    "cover": ParagraphStyle("cover", fontName="Title", fontSize=50, leading=56, textColor=colors.white, alignment=TA_CENTER),
    "coversub": ParagraphStyle("coversub", fontName="Pop", fontSize=12, leading=16, textColor=colors.HexColor("#BDC4B8"), alignment=TA_CENTER),
    "coverlang": ParagraphStyle("coverlang", fontName="PopM", fontSize=8.5, leading=11, textColor=ACC_L),
}
def P(t, s="p"): return Paragraph(t, st[s])
def bullets(items, s="p"): return [P("&bull;&nbsp;&nbsp;" + i, s) for i in items]
def table(rows, widths, header=True, small=False):
    data = [[P(c, ("cellbs" if small else "cellb") if (header and r == 0) else ("cells" if small else "cell")) for c in row] for r, row in enumerate(rows)]
    t = Table(data, colWidths=widths, repeatRows=1 if header else 0)
    style = [("VALIGN", (0, 0), (-1, -1), "TOP"), ("LINEBELOW", (0, 0), (-1, -1), 0.3, colors.HexColor("#D5DFCF")),
             ("TOPPADDING", (0, 0), (-1, -1), 2 if small else 3), ("BOTTOMPADDING", (0, 0), (-1, -1), 2 if small else 3)]
    if header: style += [("BACKGROUND", (0, 0), (-1, 0), LIGHT), ("LINEBELOW", (0, 0), (-1, 0), 0.8, ACC)]
    t.setStyle(TableStyle(style)); return t

# ---------- donnees (identiques au code livre : PluginProcessor.cpp) ----------
FACTORY = [  # nom, loudness, sustain, filter, crunch, scoop, octave (v2.0 : memes valeurs que PluginProcessor.cpp)
    ("Classic Pickle",       5.0, 5.0, 5.0, 5.0, 5.0, 0), ("Siamese Dream",        5.0, 7.0, 5.5, 10.0, 5.0, 0),
    ("Smooth Low Fuzz",      6.5, 2.5, 5.0, 8.0, 5.0, 0), ("Sputter Zone",         5.5, 4.0, 5.5, 2.0, 5.0, 0),
    ("Open Crunch",          5.0, 4.0, 6.0, 0.0, 5.0, 0), ("Scooped Power Chords", 5.0, 7.0, 6.0, 8.0, 7.0, 0),
    ("Dark Wool",            6.0, 6.0, 2.0, 8.0, 5.0, 0), ("Bright Lead",          5.5, 8.5, 7.5, 5.0, 4.0, 0),
    ("Amp Pusher",           9.5, 1.5, 6.5, 5.0, 5.0, 0), ("Bass Pickle",          5.0, 4.0, 3.5, 8.0, 6.0, 0),
    ("Doom Sludge",          6.0, 10.0, 4.5, 10.0, 7.0, 0), ("7 Words",              5.0, 6.0, 6.0, 5.0, 4.5, 0),
    ("Octave Lead",          5.0, 7.5, 6.5, 10.0, 5.0, 1)]
FACT_DESC = {
 "fr": ["Tous les potards à midi, Clip à fond : le point de départ.",
        "Un mur de guitares rock des années 90, dense et compressé. Sustain vers 14 h, Filter à peine au-dessus de midi, Crunch à fond pour une fuzz bien compressée, volume au niveau du son clair. Doublez la rythmique et panotez-la gauche / droite.",
        "Sustain vers 9 h : la fuzz lisse et ronde, juste avant la zone qui crachote.",
        "Sustain sous midi et Crunch bas : la fuzz suit davantage le jeu et les notes se cassent en s'éteignant.",
        "Crunch à 0 et Sustain modéré : la fuzz la plus ouverte et la plus dynamique.",
        "Scoop au-delà de midi et beaucoup de sustain : un grave énorme pour les power chords.",
        "Filter baissé : une fuzz épaisse, laineuse et sombre, avec un grave énorme.",
        "Beaucoup de sustain, Filter brillant et Scoop un peu sous midi : un solo qui passe devant le mix.",
        "Peu de fuzz et beaucoup de volume : pour pousser un ampli déjà saturé.",
        "Sustain modéré et filter plus sombre : le grave d'une basse (ou d'une guitare accordée bas) reste rond et plein.",
        "Sustain et Crunch à fond, Scoop vers la droite : un mur grave sans fin pour les riffs lents et lourds.",
        "Un riff haché, épais et agressif, mais net et précis. Sustain juste après midi, Filter un peu brillant, Scoop un peu sous midi pour garder un grave serré. Jouez-le en palm mute, bien serré, dans un ampli à fort gain.",
        "Inverseur Octave en haut (Fat) : beaucoup de sustain et un filter un peu brillant. Jouez des notes seules au micro manche, au-delà de la 12e case, pour l'octave au-dessus aux accents de modulateur en anneau ; les accords deviennent une fuzz rugueuse et chaotique."]}
def pc(v): return f"{round(v * 10)} %"
OC = {"fr": ("off", "Fat", "Bright")}

T = {
"fr": dict(
 lang="FRANÇAIS", sub="Fuzz jumbo", ver="Notice d'utilisation &nbsp;·&nbsp; version " + VERSION,
 intro_t="1. Présentation",
 intro=["<b>STRONG PICKLE</b> est un plugin NINE HANDS | DSP, une fuzz au grave énorme et à la saturation très dense, avec six potards (Loudness, Sustain, Filter, Scoop, Clip, Crunch) et deux inverseurs (Voice et Octave).",
        "Le signal traverse trois étages d'écrêtage séparés par des filtres : grave et aigu sont retirés avant la fuzz, qui reste donc définie, puis Filter et Scoop modèlent le son avant le dernier étage, le plus franc.",
        "Les trois petits potards affinent le caractère : <b>CRUNCH</b> règle la compression de la fuzz, <b>SCOOP</b> l'équilibre entre grave et médiums, <b>CLIP</b> la dureté de l'écrêtage. L'inverseur <b>VOICE</b> choisit entre deux voix : 1, pleine et grave ; 2, plus serrée et plus en avant.",
        "L'inverseur <b>OCTAVE</b> ajoute l'octave au-dessus : un déphaseur attaque deux diodes Schottky qui redressent le signal en double alternance, avant la fuzz, avec ses deux voix Fat et Bright."],
 inst_t="2. Installation",
 inst=[("Windows", "Téléchargez <b>StrongPickle-VST3-Windows.zip</b> (Releases du dépôt GitHub Nine-Hands-Dsp/Strong-Pickle, ou compilez le projet avec NineHands Compilateur / <b>COMPILER_Windows.bat</b>), puis copiez le dossier <b>Strong Pickle.vst3</b> dans <b>C:\\Program Files\\Common Files\\VST3</b>."),
       ("macOS", "Téléchargez <b>StrongPickle-VST3-macOS.zip</b> (même page, ou compilez avec <b>COMPILER_macOS.command</b>), puis copiez <b>Strong Pickle.vst3</b> dans <b>~/Bibliothèque/Audio/Plug-Ins/VST3</b>. Si macOS le bloque, tapez <b>xattr -cr ~/Library/Audio/Plug-Ins/VST3/Strong\\ Pickle.vst3</b> dans le Terminal. Le binaire est universel (Apple Silicon et Intel)."),
       ("Reaper", "Options &gt; Préférences &gt; Plug-ins &gt; VST &gt; <b>Re-scan</b>. Le plugin apparaît sous le nom <b>Strong Pickle</b>, dans le dossier Nine Hands DSP. Pour le piloter avec des footswitchs et pédales d'expression MIDI, la piste doit recevoir le MIDI du contrôleur (armement ou monitoring d'entrée, entrée MIDI réglée sur votre appareil, par exemple la M-Vave Chocolate Plus).")],
 ov_t="3. Vue d'ensemble de l'interface",
 ov_rows=[["#", "Commande", "Rôle"],
   ["1", "LOUDNESS", "Volume de sortie. Glisser vers le haut / le bas, molette, double-clic = valeur par défaut, clic droit = MIDI Learn (valable pour toutes les commandes)."],
   ["2", "SUSTAIN", "Quantité de fuzz."],
   ["3", "FILTER", "Tonalité : sombre et gras à gauche, brillant et fin à droite."],
   ["4", "Petit potard CRUNCH", "À gauche = fuzz plus ouverte et dynamique, vers la droite = de plus en plus compressée et franche."],
   ["5", "Petit potard SCOOP", "À gauche = grave allégé et médiums en avant, à midi = voix classique, à droite = grave énorme et aigu coupé."],
   ["6", "Petit potard CLIP", "Dureté de l'écrêtage : à fond (par défaut) = franc, vers la gauche = plus doux."],
   ["7", "Barre de presets / ligne d'état", "Flèches, toujours affichées : preset précédent / suivant (usine, puis votre dossier). Clic sur le nom : menu des presets. Pendant un réglage : valeur en direct de la commande."],
   ["8", "PICKLE", "S'allume en vert quand l'effet est actif."],
   ["9", "LED", "Verte = effet actif, éteinte = bypass."],
   ["10", "Footswitch", "Effet actif / bypass."],
   ["11", "OUT", "Jack de sortie."],
   ["12", "IN", "Jack d'entrée."],
   ["13", "Inverseur VOICE", "2 voix : haut = 1 (par défaut), pleine et grave ; bas = 2, grave allégé, médiums et aigu en avant."],
   ["14", "Inverseur OCTAVE", "3 positions : haut = Fat, milieu = sans octave, bas = Bright."],
   ["15", "LED d'octave", "Verte = octave en service (Fat ou Bright), effet actif."]],
 ctl_t="4. Les commandes en détail",
 ctl=[("SUSTAIN", "Règle la quantité de fuzz : c'est le gain devant le premier étage d'écrêtage. En début de course, la fuzz est légère et suit votre jeu ; vers 20 – 30 %, elle devient franche ; à midi, le son est carré et tient longtemps ; au-delà, le niveau ne monte presque plus mais les notes tiennent encore plus et le grave comme l'aigu s'élargissent."),
      ("FILTER", "La tonalité : un fondu entre une branche grave et une branche aiguë. Tout à gauche, il ne reste que le grave et le bas-médium ; à midi, la fuzz est pleine et un peu voilée ; à droite, l'attaque et le grain ressortent."),
      ("LOUDNESS", "Volume de sortie. 0 = coupé ; à midi, la fuzz est à peu près au niveau du son en bypass ; à fond, elle est 12 dB plus forte. Le volume monte d'un coup d'environ 8 dB juste avant midi (entre 47 et 50 %) : la plage utile est de midi à fond."),
      ("Petit potard CRUNCH", "Règle la compression de la fuzz. <b>Vers la gauche</b> : saturation un peu plus douce, qui laisse passer davantage les nuances. <b>Vers la droite</b> : fuzz plus compressée, plus franche, avec un peu plus de grave et d'aigu. L'effet est subtil quand le Sustain est haut ; Sustain bas, tourner Crunch vers la gauche baisse aussi le niveau, jusqu'à 9 dB."),
      ("Petit potard SCOOP", "Règle l'équilibre entre grave et médiums. <b>Vers la gauche</b> : le grave s'allège et les médiums passent devant, idéal dans un mix chargé. <b>À midi</b> : la voix classique. <b>Vers la droite</b> : le grave gonfle ; au-delà de 80 %, l'aigu se coupe nettement et la fuzz devient très sombre."),
      ("Petit potard CLIP", "Règle la dureté de l'écrêtage. <b>À fond</b> (100 %, par défaut) : la fuzz franche et pleine. <b>Vers la gauche</b> : une saturation plus douce, qui suit davantage le jeu ; Sustain bas, le niveau baisse aussi : remontez Loudness au besoin."),
      ("Inverseur VOICE", "Choisit la voix de la fuzz. <b>1</b> (en haut, par défaut) : la voix pleine, avec tout le grave. <b>2</b> (en bas) : le grave s'allège d'environ 6 dB sous 400 Hz, les médiums et l'aigu montent d'environ 3 dB au-dessus de 1 kHz ; la fuzz est plus serrée et passe mieux dans un mix chargé. Le volume reste à peu près le même ; Sustain très bas, la voix 2 sort un peu plus fort."),
      ("Projets et presets d'avant la 2.0", "Le potard <b>Crunch</b> tourne vers la droite pour compresser : les anciens réglages sont retournés automatiquement à l'ouverture. À réglage égal, la fuzz sort environ 7 dB plus bas qu'avant ; remontez Loudness au besoin. Projets et presets des versions 2.0 et 2.1 : Voice, qui se réglait en pourcentage, prend la position la plus proche (1 en dessous de 50 %, 2 à partir de 50 %)."),
      ("Inverseur OCTAVE", "Un inverseur à 3 positions. <b>Milieu</b> : la fuzz seule, sans octave. <b>En haut, FAT</b> et <b>en bas, BRIGHT</b> : l'octave au-dessus. Avant le Sustain, un déphaseur (sorties collecteur et émetteur, légèrement déséquilibrées comme sur un vrai circuit) attaque deux diodes Schottky sur une charge commune : les deux alternances sont repliées vers le haut, la fréquence double (une octave au-dessus), puis la fuzz l'écrête. Le condensateur de liaison après le redresseur fait la voix : <b>Fat</b> = 15 nF, l'octave pleine avec son grave et un peu de la note d'origine ; <b>Bright</b> = 1 nF, une octave plus fine et plus perçante où la note d'origine disparaît presque. Le résultat est le meilleur sur des notes seules, micro manche, au-delà de la 12e case ; les notes graves et les accords donnent une fuzz rugueuse aux accents de modulateur en anneau, et le seuil des diodes fait crachoter la fin des notes. Le niveau est calé sur celui de la fuzz sans octave. Un clic dans la moitié haute de l'inverseur le monte d'un cran, dans la moitié basse le descend d'un cran.")],
 sw_cap="Petits potards : Scoop et Crunch à midi, Clip à fond ; puis Crunch à 0 ; puis Clip à 40 %.",
 oc_cap="Inverseurs : Voice 1 et 2, puis Octave au milieu (sans octave), en haut (Fat) et en bas (Bright).",
 fs_t="5. Footswitch, LED et noise gate",
 fs=["<b>Footswitch</b> : il bascule dès l'appui et le bouton s'assombrit tant qu'on appuie. En bypass, le signal sec passe, aligné dans le temps sur la latence du sur-échantillonnage annoncée au DAW.",
     "<b>LED et PICKLE</b> : quand l'effet est actif, la LED du milieu s'allume en vert (avec son halo sur la façade) et le mot <b>PICKLE</b> s'allume en vert ; les deux s'allument et s'éteignent ensemble, en fondu. La seconde LED verte, à gauche de l'inverseur OCTAVE, s'allume (avec la même lumière sur la façade) quand l'octave est en service, Fat ou Bright, et que l'effet est actif.",
     "<b>Noise gate</b> (clic droit &gt; Settings) : <b>Light</b> par défaut, ou Off, Medium, Strong pour des micros bruyants. Il s'ouvre instantanément à la note suivante et laisse les notes s'éteindre en douceur. N'agit que sur l'effet."],
 on_cap="Bypass, puis effet actif : PICKLE et LED allumés en vert.",
 midi_t="6. MIDI",
 midi_intro=["Toutes les commandes se pilotent depuis un contrôleur MIDI (footswitchs, pédales d'expression, potards). Strong Pickle écoute tous les canaux MIDI. <b>Aucun CC n'est assigné d'office</b> : vous choisissez chacun avec le <b>MIDI Learn</b>, le plugin ne réagit donc jamais à un contrôleur que vous n'avez pas assigné vous-même."],
 midi_hdr=["Commande", "Assignation", "Type"],
 midi=[["Loudness", "MIDI Learn", "Continu (0-127 = toute la course)"], ["Sustain", "MIDI Learn", "Continu"], ["Filter", "MIDI Learn", "Continu"],
       ["Scoop", "MIDI Learn", "Continu"], ["Clip", "MIDI Learn", "Continu"], ["Crunch", "MIDI Learn", "Continu"],
       ["Footswitch", "MIDI Learn", "À accrochage : 127 = on, 0 = off"],
       ["Voice", "MIDI Learn", "2 zones : 0-63 = 1, 64-127 = 2"],
       ["Octave", "MIDI Learn", "3 zones : 0-42 = off, 43-84 = Fat, 85-127 = Bright"]],
 learn=["<b>MIDI Learn</b> : clic droit sur une commande, choisissez <b>MIDI Learn: &lt;nom&gt; (CC n)</b> (<b>—</b> si rien n'est assigné), puis bougez la pédale d'expression ou appuyez sur le bouton MIDI. La ligne d'état affiche <b>MIDI Learn: move a control for Sustain</b>, puis confirme pendant 2 secondes, par ex. <b>Sustain = CC 64</b>. Un CC déjà utilisé par une autre commande passe à la nouvelle. <b>Clear MIDI</b> retire une assignation ; clic droit &gt; MIDI &gt; <b>Clear all MIDI assignments</b> les retire toutes. Les assignations sont sauvegardées avec le projet. Les anciens projets restés sur l'ancienne table d'usine (CC 20 à 26, jamais modifiée) s'ouvrent sans assignation ; un projet où vous aviez changé au moins une assignation garde ses assignations.",
        "<b>Pédales d'expression</b> : les mouvements ne sont jamais saccadés. Strong Pickle rejoint chaque nouvelle valeur par une rampe sur le temps mesuré entre deux messages ; la course réelle de votre pédale est apprise automatiquement (une pédale qui n'envoie que 2 à 116 atteint quand même exactement 0 et 100 %). Pour un potard sur un CC de 0 à 31, le CC n+32 est lu comme sa partie fine (14 bits).",
        "<b>Footswitch MIDI</b> : à accrochage, 127 = effet actif et 0 = bypass. Tous les paramètres sont aussi automatisables dans le DAW."],
 win_t="7. Fenêtre",
 win=["Strong Pickle utilise le format pédale simple d'Echoflex et de Doorn : elle ne peut jamais être réduite sous 60 %. Clic droit &gt; <b>Plugin Size</b> : <b>60 %</b>, <b>75 %</b> ou <b>100 %</b> pour cette fenêtre, « (Default) » indiquant la taille par défaut ; <b>Default Size</b> choisit la taille d'ouverture de toutes les nouvelles fenêtres de Strong Pickle (réglage commun à toutes les instances, enregistré sur l'ordinateur) et redimensionne aussitôt la fenêtre courante. La taille choisie pour une fenêtre est enregistrée avec le projet ; sinon, la fenêtre s'ouvre à la taille par défaut (60 % tant que vous n'en avez pas choisi une autre). Vous pouvez aussi tirer le coin en bas à droite jusqu'à 150 % (les proportions sont conservées).",
      "La <b>barre de presets</b> et la <b>ligne d'état</b> partagent la même pastille. Au repos, elle affiche le nom du preset en cours, suivi de « * » dès qu'un réglage a changé, et l'état du bypass. Les flèches restent affichées tout le temps. Dès qu'un réglage bouge (souris, molette, automation, MIDI), la ligne d'état prend sa place et affiche la valeur en direct (potards en %, par ex. <i>Sustain 64 %</i>, <i>Voice 2</i>) ainsi que les messages du MIDI Learn ; elle remplace aussitôt le nom du preset (jamais les deux en même temps), s'efface 2,5 s après le dernier mouvement et la barre de presets revient. Un clic sur la pastille pendant que la ligne d'état est affichée fait revenir la barre de presets tout de suite."],
 bar_cap="La même pastille au repos (barre de presets) et pendant un réglage (ligne d\'état).",
 pre_t="8. Presets",
 pre=["Utilisez les flèches de la barre de presets, cliquez sur son nom, faites un clic droit n'importe où, ou passez par le menu de presets de votre DAW. <b>Save User Preset</b> et <b>Load User Preset</b> (menu de la barre ou clic droit) enregistrent et chargent autant de presets que vous voulez dans un dossier de votre choix, sous-dossiers compris. <b>Preset Folder</b> choisit ce dossier : un par pédale, ou un seul pour toutes les pédales. Les flèches parcourent les presets d'usine, puis ceux du dossier. Tous les presets d'usine ont Clip à fond et Voice sur 1."],
 fac_hdr=["N°", "Preset", "Loud. / Sust. / Filter (%)", "Crunch / Scoop (%) · Octave", "Description"],
 tips_t="9. Conseils d'utilisation",
 tips=["Dans Reaper, placez Strong Pickle <b>avant</b> votre simulateur d'ampli (par exemple avant Ampire, suivi d'Impulse pour le baffle), avec un ampli clair ou légèrement crunch, comme avec une pédale.",
       "Pour une 7 cordes en Sol ou des accordages plus bas, gardez le Sustain sous midi et le Filter un peu baissé : les cordes graves restent définies au lieu de crachoter. Au-delà de midi, les palm mutes deviennent un mur.",
       "Pour pousser un ampli déjà saturé, gardez le Sustain bas et montez le Loudness.",
       "Comme beaucoup de fuzz, elle réagit au potard de volume de la guitare : baissez-le pour éclaircir la fuzz."],
 tech_t="10. Caractéristiques techniques",
 tech=[["Format", "VST3 (Windows 64 bits, macOS universel)"], ["Canaux", "Mono ou stéréo ; polarité de sortie inversée"],
       ["Latence", "31 échantillons (filtre de sur-échantillonnage), annoncée au DAW"], ["Commandes", "Loudness, Sustain, Filter, Scoop, Clip, Crunch ; inverseurs Voice et Octave ; noise gate"],
       ["Loudness", "coupé à environ +12 dB par rapport à midi"],
       ["Traitement", "trois étages d'écrêtage et leurs filtres ; Octave : déphaseur et redresseur Schottky ; sur-échantillonnage x4, paramètres lissés"], ["Processeur", "environ 9 % d'un cœur à 48 kHz (stéréo), selon l'ordinateur"],
       ["MIDI", "tous les canaux ; MIDI Learn sur les 9 commandes (rien d'assigné par défaut), CC 14 bits"],
       ["Fenêtre", "Plugin Size 60 % / 75 % / 100 %, taille par défaut des nouvelles fenêtres au choix (60 % au départ), jusqu'à 150 %, jamais sous 60 % ; anti-gel v2 sous Windows"]]),
}

W = A4[0] - 36 * mm
def section(lang):
    t = T[lang]; f = []
    f.append(NextPageTemplate("p"))
    COVER_TEXT.update(lang=t["lang"], sub=t["sub"], ver=t["ver"])      # couverture dessinee a positions fixes (cover_bg)
    f.append(Spacer(1, 1)); f.append(PageBreak())
    f.append(P(t["intro_t"], "h1")); f += [P(x) for x in t["intro"]]
    f.append(P(t["inst_t"], "h1"))
    for h, x in t["inst"]: f.append(P(h, "h2")); f.append(P(x))
    f.append(PageBreak())
    f.append(P(t["ov_t"], "h1"))
    ov = Table([[[img(annotated, 92 * mm), Spacer(1, 5 * mm), img(on_img, 80 * mm), P(t["on_cap"], "small")],
                 table(t["ov_rows"], [9 * mm, 27 * mm, W - 96 * mm - 36 * mm])]], colWidths=[96 * mm, W - 96 * mm])
    ov.setStyle(TableStyle([("VALIGN", (0, 0), (-1, -1), "TOP"), ("LEFTPADDING", (0, 0), (-1, -1), 0)]))
    f.append(ov); f.append(PageBreak())
    f.append(P(t["ctl_t"], "h1"))
    for h, x in t["ctl"]:
        if h == "Inverseur OCTAVE": f.append(KeepTogether([Spacer(1, 2 * mm), img(sw_img, W * 0.60), P(t["sw_cap"], "small")]))
        f.append(P(h, "h2")); f.append(P(x))
    f.append(KeepTogether([Spacer(1, 2 * mm), img(oc_img, W * 0.60), P(t["oc_cap"], "small")]))
    f.append(P(t["fs_t"], "h1"))
    f += bullets(t["fs"])
    f.append(P(t["midi_t"], "h1")); f += [P(x) for x in t["midi_intro"]]
    f.append(KeepTogether([table([t["midi_hdr"]] + t["midi"], [36 * mm, 26 * mm, W - 62 * mm])]))
    f.append(Spacer(1, 2 * mm)); f += bullets(t["learn"])
    f.append(P(t["win_t"], "h1")); f.append(P(t["win"][0]))
    wt = Table([[[P(t["win"][1])], [img(bar_img, 66 * mm), P(t["bar_cap"], "small")]]], colWidths=[W - 70 * mm, 70 * mm])
    wt.setStyle(TableStyle([("VALIGN", (0, 0), (-1, -1), "TOP"), ("LEFTPADDING", (0, 0), (0, 0), 0)]))
    f.append(wt)
    f.append(P(t["pre_t"], "h1")); f += [P(x) for x in t["pre"]]
    rows = [t["fac_hdr"]]
    for i, (n, l, s, fi, cr, sc, oc) in enumerate(FACTORY):
        rows.append([str(i + 1), "<b>" + n + "</b>", f"{round(l * 10)} / {round(s * 10)} / {round(fi * 10)}", f"{round(cr * 10)} / {round(sc * 10)} · {OC[lang][oc]}", FACT_DESC[lang][i]])
    f.append(table(rows, [8 * mm, 26 * mm, 22 * mm, 24 * mm, W - 80 * mm], small=True))
    f.append(P(t["tips_t"], "h1")); f += bullets(t["tips"], "tip")
    f.append(KeepTogether([P(t["tech_t"], "h1"), table(t["tech"], [26 * mm, W - 26 * mm], header=False, small=True)])); f.append(Spacer(1, 4 * mm))
    f.append(PageBreak())
    return f

def deco(c, doc):
    c.saveState()
    c.setFillColor(DARK); c.rect(0, A4[1] - 6 * mm, A4[0], 6 * mm, stroke=0, fill=1)
    c.setFillColor(ACC); c.rect(0, A4[1] - 6.8 * mm, A4[0], 0.8 * mm, stroke=0, fill=1)
    c.setFont("Pop", 7.5); c.setFillColor(GREY)
    c.drawString(18 * mm, 10 * mm, "Strong Pickle (NINE HANDS | DSP) · v" + VERSION)
    c.drawRightString(A4[0] - 18 * mm, 10 * mm, str(doc.page))
    c.restoreState()

doc = BaseDocTemplate(OUT, pagesize=A4, leftMargin=18 * mm, rightMargin=18 * mm, topMargin=16 * mm, bottomMargin=18 * mm,
                      title="STRONG PICKLE - Notice v" + VERSION, author="NINE HANDS | DSP")
# ---- Couverture « minimale » (modele 6, valide nov. 2026) : gabarit fixe commun a toutes les notices ----
# Mesures en mm depuis le HAUT de la page A4, sauf le logo (depuis le bas). Aucun autre element.
COVER_TEXT = {}
COVER_NAME = "STRONG PICKLE"
PEDAL_H, PEDAL_MAXW, PEDAL_TOP = 82 * mm, 115 * mm, 84 * mm      # pedale (boitier + jacks, sans reflet) centree horizontalement
LANG_TOP = 18 * mm                                               # « FRANÇAIS » centre, Poppins Medium 8,5 pt, vert clair
NAME_TOP, NAME_PT = 194 * mm, 30                                 # nom : Barlow Condensed ExtraBold 30 pt, approche 0,5 x corps
SUB_TOP, SUB_PT = 208 * mm, 10                                   # mention courte : Poppins 10 pt, approche 1,5 pt, gris clair
LOGO_W, LOGO_BOTTOM = 38 * mm, 22 * mm                           # logo blanc centre en bas
BAND_H = 3 * mm                                                  # bandeau couleur d'accent en BAS de page
def cover_bg(c, doc):
    c.saveState(); c.setFillColor(colors.black); c.rect(0, 0, A4[0], A4[1], stroke=0, fill=1)
    c.setFillColor(ACC); c.rect(0, 0, A4[0], BAND_H, stroke=0, fill=1)
    def line(text, top, font, size, cs, col):
        w = pdfmetrics.stringWidth(text, font, size) + cs * (len(text) - 1)
        t = c.beginText((A4[0] - w) / 2, A4[1] - top - size * 0.8); t.setFont(font, size); t.setCharSpace(cs)
        t.setFillColor(col); t.textOut(text); c.drawText(t)
    line(COVER_TEXT["lang"], LANG_TOP, "PopM", 8.5, 0, ACC_L)
    ci = Image.open(cover); iw, ih = ci.size
    cw = iw / 1.32; ch = (ih - int(cw * 0.16)) / 1.2; pad = int(cw * 0.16)     # geometrie de pickle_cover_cutout.png
    k = min(PEDAL_H / ch, PEDAL_MAXW / cw)
    dw, dh = iw * k, ih * k
    y0 = A4[1] - (PEDAL_TOP + (PEDAL_H - ch * k) / 2) + pad * k            # haut de l'image (pedale centree dans sa boite)
    c.drawImage(cover, (A4[0] - dw) / 2, y0 - dh, dw, dh)
    line(COVER_NAME, NAME_TOP - NAME_PT * 0.02, "Title", NAME_PT, NAME_PT * 0.5, colors.white)
    line(COVER_TEXT["sub"], SUB_TOP, "Pop", SUB_PT, 1.5, colors.HexColor("#BDC4B8"))
    lw, lh = Image.open(LOGO_PNG).size
    c.drawImage(LOGO_PNG, (A4[0] - LOGO_W) / 2, LOGO_BOTTOM, LOGO_W, LOGO_W * lh / lw, mask="auto")
    c.restoreState()
doc.addPageTemplates([PageTemplate(id="cover", frames=[Frame(doc.leftMargin, doc.bottomMargin, doc.width, doc.height, id="fc")], onPage=cover_bg),
                      PageTemplate(id="p", frames=[Frame(doc.leftMargin, doc.bottomMargin, doc.width, doc.height, id="f")], onPage=deco)])
fr = section("fr")              # notices en francais uniquement (couverture noire FRANCAIS)
doc.build(fr[:-1])
print(OUT)
