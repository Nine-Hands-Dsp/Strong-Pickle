# Strong Pickle — dossier d'intégration du nouveau design (v018)

Livraison pour l'intégrateur du VST (base : dépôt `Nine-Hands-Dsp/Strong-Pickle`, JUCE).
Source de vérité : le **mockup** `Pickle_Mockup_Design_v004.svg` et le rendu validé `preview/render_validated_v018.png`. Positions, tailles et proportions ne doivent pas être modifiées.

> Préparé à partir du README et de `Layout.h` du dépôt ; `PluginEditor.cpp` n'a pas pu être lu. La correspondance avec le code existant (noms de fichiers, façon de dessiner les calques) est donc à confirmer, voir §7.

## 1. Contenu

```
assets/
  background.png                 fond statique 1235 × 1800 (RGBA, transparent autour du boîtier)
  knobs/pickle_set/              potard « Pickle » (avec couronne blanche) : calques, filmstrip, header JUCE, règles   -> LOUDNESS, SUSTAIN, FILTER
  knobs/scoop_set/               potard « Pickle Scoop » (sans couronne blanche), même structure                      -> SCOOP, CRUNCH, CLIP
  knobs/juce_prefixed/           mêmes fichiers JUCE avec préfixes pickle_ / scoop_ (évite la collision de noms dans BinaryData)
  switch/octave_switch_{top,mid,bottom}.png   inverseur OCTAVE (droite) : 3 états complets
  switch/voice_switch_{top,bottom}.png        inverseur VOICE (gauche) : 2 états complets (haut = 1, par défaut)
  leds/led_bypass_on_glow.png    LED du milieu allumée + halo vert (calque exact)
  leds/led_octave_on_glow.png    LED de droite allumée + halo (même traitement)
  pickle/pickle_glow_green.png   « PICKLE » allumé en vert (proposition)
preview/                         rendu validé, fond seul, état par défaut, exemple d'états actifs
layout_meta.json                 toutes les positions en px (lisible par script)
Layout_new.h                     constantes de référence au format de Layout.h (en points)
source/                          scripts de génération (référence)
```

## 2. Repère et échelle

- Images en **pixels du mockup : 1235 × 1800**. Le repère de `Layout.h` est **617,5 × 900 pt = px / 2** : aucune remise à l'échelle.
- Chaque calque est une fenêtre à poser à son origine (px), au pixel près. Recomposés sur le fond, ils redonnent le rendu validé (écart moyen 0,00017 ; max 16/255 sur quelques bords anti-aliasés).
- **Ombres et occlusion** de tous les objets (potards, footswitch, LEDs) sont **déjà dans le fond** : ne rien ajouter en code (règle des potards : « ne pas ajouter d'ombres ou de lueurs contraires »).

## 3. Ordre de dessin

1. `background.png` (contient les découpes noires des inverseurs, mais ni les inverseurs ni les potards)
2. Les 6 potards (piles de calques ou filmstrip, §4)
3. Les inverseurs OCTAVE et VOICE : une image chacun (§5)
4. LEDs allumées (`led_*_on_glow.png`), fondu possible
5. `pickle_glow_green.png` quand l'effet est actif
6. Textes de l'écran preset, par-dessus la découpe noire

État « repos » du fond : LEDs éteintes (vert sombre), pas de halo, pas de potard, pas d'inverseur.

## 4. Potards (6 potards, même course)

Les **6 potards** sont de vrais potards continus, avec la **même course** : **−135° → +135°**, 0° = 12 h, rotation positive = sens horaire. Deux jeux de calques (exports Knobsmith, **fournis tels quels** avec leur `REGLES_INTEGRATION.txt`, à lire) :

| Potard | Jeu | Centre = pivot (px) | Rayon chapeau (px) | Coin haut-gauche du carré à dessiner (px) | Côté du carré (px) |
|---|---|---|---|---|---|
| LOUDNESS | Pickle (couronne blanche) | (326.25 ; 276.0) | 130 | 194.937 ; 144.687 | 262.626 |
| SUSTAIN | Pickle (couronne blanche) | (908.75 ; 276.0) | 130 | 777.437 ; 144.687 | 262.626 |
| FILTER | Pickle (couronne blanche) | (617.5 ; 437.13) | 80 | 536.692 ; 356.322 | 161.616 |
| SCOOP | Pickle Scoop (sans couronne blanche) | (326.25 ; 654.0) | 65 | 260.593 ; 588.343 | 131.313 |
| CRUNCH | Pickle Scoop (sans couronne blanche) | (908.75 ; 654.0) | 65 | 843.093 ; 588.343 | 131.313 |
| CLIP | Pickle Scoop (sans couronne blanche) | (617.5 ; 723.63) | 65 | 551.843 ; 657.973 | 131.313 |

**Taille de dessin :** l'image fait 800 × 800 px dont **792 px visibles** : le carré à dessiner mesure **2 × rayon × 800/792**, centré sur le potard (valeurs ci-dessus ; en points : `knobDraw[]` dans `Layout_new.h`). Ne pas dessiner à 2 × rayon.

**Règles reprises de `REGLES_INTEGRATION.txt` :**
- Pile (dessous → dessus) : `0_couronne` TOURNE, `1_centre` TOURNE, `2_reflet` **FIXE** (jamais tourné), `3_indicateur` TOURNE. Même angle et même pivot pour les calques qui tournent ; ne jamais rééchantillonner les calques fixes ; ne pas recolorer.
- Reflet masqué : `A_final = A_reflet × A(couronne ∪ centre tournés)`, source-over. Variante sûre sans masque : `2_reflet_sur.png`.
- **Intégration conseillée : filmstrip précalculé** (`juce/filmstrip.png`, 128 images de 128 px, `image = round(valeur × 127)`). Pour les gros potards (carré de ~131 pt) préférer `filmstrip_128x256@2x.png` ou les calques en direct, pour garder la netteté.
- Lumière haut-gauche 45° : déjà cohérente avec le reste du design.

**⚠ À vérifier côté code :** le mode « calques en direct » de `Knobsmith_JUCE.h` masque le reflet avec la **couronne seule** (`maskKey = "couronne"`). Or l'alpha de la couronne ne couvre que l'anneau extérieur : le masque correct est couronne **+ centre** (contrôlé : l'écart avec `apercu.png` passe de 0,066 à 0,0008). Utiliser le filmstrip, ou corriger le masque, ou prendre `_sur`.
**BinaryData :** les deux jeux ont les mêmes noms de fichiers (`couronne.png`, …) : utiliser les copies préfixées de `juce_prefixed/` (headers adaptés `Knobsmith_JUCE_pickle.h` / `_scoop.h`) ou renommer.

## 5. Inverseurs OCTAVE (droite, 3 positions) et VOICE (gauche, 2 positions), LEDs

- **OCTAVE** : 3 images complètes `octave_switch_top|mid|bottom.png`, fenêtre **74 × 148 px à l'origine (937 ; 1256)** (image du switch : 67 × 141 px à (940,25 ; 1259,5), centre (973,75 ; 1330)). Haut = **FAT**, milieu = off, bas = **BRIGHT**.
- **VOICE** : 2 images complètes `voice_switch_top|bottom.png`, fenêtre **74 × 148 px à l'origine (224 ; 1256)** (image : 67 × 141 px à (227,75 ; 1259,5), centre **(261,25 ; 1330)**). Haut = **1 (position par défaut)**, bas = **2**. Mêmes dimensions que l'inverseur OCTAVE. Repères de texte : « 1 » au-dessus, « 2 » au-dessous, « VOICE » à gauche (cuits dans le fond).
- Les images se posent directement sur les découpes noires du fond ; le plugin avait une image intermédiaire de ~55 ms pendant la bascule.
- LED bypass (milieu) : centre **(617,5 ; 1330)** ; LED octave (droite) : centre **(845 ; 1330)** ; lentille 53 px dont **50 px visibles** (anneau de découpe noir de 4 px par-dessus).
- Surcalques `led_bypass_on_glow.png` (origine **477 ; 1190**) et `led_octave_on_glow.png` (origine **705 ; 1190**), 280 × 280 px : lentille allumée **et** halo vert, alpha normal, calculés pour reproduire exactement le rendu allumé. LED octave : allumée quand le levier n'est pas au milieu (à confirmer).

## 6. Footswitch, écran preset, boîtier

- **Footswitch hexagonal** : boîte (502,02 ; 1430) → 231,04 × 200 px, centre (617,54 ; 1530). Cuit dans le fond. Bouton rond : rayon **74,5 px** (anneau 76,5) pour l'assombrissement à l'appui.
- **Écran preset** : découpe noire pure, capsule **715,5 × 68 px à (259,75 ; 906)**, rayon 34. Zone utile : **712,5 × 65 px à (261,25 ; 907,5)** (l'anneau de découpe de 4 px recouvre 1,5 px du bord). Une seule pastille : barre de presets et ligne d'état au même endroit (`statusRect = presetRect`). Reflet du plastique (roughness 0,2) et liseré du bord **cuits dans le fond** ; le texte se dessine par-dessus. Police de départ proposée : 15 pt.
- **Boîtier** : silhouette x 35 → 1200, y 0 → 1800, rayon 60. **Jacks** cuits dans le fond (35 × 210 px à x 0 et x 1200, centrés à y = 940), sans ombre.
- **Textes, logos** (LOUDNESS, SUSTAIN, FILTER, scoop, crunch, clip, STRONG, PICKLE, 1, 2, VOICE, FAT, BRIGHT, OCTAVE, out, in, NINE HANDS | DSP) : **cuits dans le fond** (Arial Bold, sérigraphie, halo vert sombre). Ne plus les dessiner en vectoriel (`texts[]`, `pickleText`, `logoPos`, `ticks[]` de l'ancien `Layout.h`). SCOOP / CRUNCH : positions volontairement inversées par rapport à l'ancien `Layout.h` ; ce ne sont plus des inverseurs.

## 7. Points à confirmer avant intégration

1. **Indicateur des potards violets (7900F9)** : le brief parle de potards « sans indicateur ». Je l'ai lu comme « sans couronne blanche » : le jeu Pickle Scoop contient bien une barrette (calque `3_indicateur`). Si l'indicateur doit disparaître sur SCOOP / CRUNCH / CLIP, il suffit de ne pas dessiner ce calque (et de régénérer le filmstrip sans lui).
2. **CLIP** : nouveau potard (sous FILTER) : fonction et valeurs à définir côté plugin. **VOICE** : fonction de l'inverseur 2 positions (1 / 2) à définir côté plugin.
3. **Proportions des images de l'inverseur VOICE** : les crops fournis (463 × 1015) ont un rapport légèrement différent de l'emplacement du mockup (67 × 141) ; ils sont calés sur la boîte du mockup (écart de ~4 % sur la hauteur, imperceptible sur le disque).
4. **Textes cuits** : si la mise en page vectorielle du plugin doit rester, il faut un fond sans texte (à demander).
5. **PICKLE vert** : calque proposé, dérivé des lettres du fond, non validé par le design.
6. **LED octave** : même halo que la LED bypass (non spécifié).
7. **Footswitch appuyé** : pas de sprite dédié ; assombrir le bouton rond en code.
8. **Taille des filmstrips** : 128 px (256 en @2x) pour des carrés de dessin de 131 / 82 / 66 pt : vérifier la netteté, sinon régénérer à la taille voulue depuis les calques.
9. **Éléments non redessinés dans ce mockup** : le mockup v004 ne contient que potards, inverseurs et textes ; boîtier, jacks, écran preset, LEDs, footswitch et logos sont repris à l'identique des mockups précédents.
10. **Polices** : textes cuits en Arial / Arial Bold ; rien à embarquer.
11. **Fichiers existants** (`led_on.png`, `glow_yellow*.png`, `toggle_strip.png`, `fs_refl.png`, `pickle_glow.png`) : remplacés par les calques ci-dessus ; leur usage exact dans `PluginEditor.cpp` n'a pas été vérifié.

## 8. Régénération

`source/render.py` (variable `MODE` = `design`, `static`, `lit_bypass`, `lit_oct`) produit les rendus ; `source/make_export.py` en tire les calques ; `source/make_texts.py` fabrique le masque des textes. Chemins propres à l'environnement de production : scripts fournis à titre de référence.
