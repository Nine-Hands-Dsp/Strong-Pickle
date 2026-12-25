# StrongPickle – historique des modifications

## 2.5.1 (25 déc. 2026)
- Une taille de fenêtre changée à la main (menu Plugin Size ou coin tiré à la souris) vaut tant que la session est ouverte, même si la fenêtre est fermée puis rouverte. Elle n'est plus enregistrée : à la réouverture du projet, la fenêtre est à la taille par défaut.

## 2.5.0 (25 déc. 2026)
- La fenêtre s'ouvre tout de suite à la bonne taille : la taille par défaut choisie, jamais une autre avant.
- Une taille changée dans une fenêtre (menu Plugin Size ou coin tiré à la souris) est gardée, à la taille exacte, et enregistrée avec le projet.
- Default Size : une taille par défaut pour ce plugin (This Plugin) ou pour tous les plugins NINE HANDS | DSP (All My Plugins). Le dernier choix gagne : il s'applique à toutes les fenêtres, dans tous les projets.
- Un preset rappelé ou une annulation ne change jamais la taille d'une fenêtre.

## 2.4.0 (25 déc. 2026)
- Son nettement plus juste sur tous les potards, seuls ou combinés, et dans les deux positions de VOICE : grain, attaque et compression de la fuzz.
- Aigu : plus de mordant au-dessus de 8 kHz quand le Sustain est à midi ou plus.
- Grave : plus de grondement sous 50 Hz.
- Polarité de sortie inversée par rapport aux versions précédentes : à savoir si la fuzz est mélangée en parallèle avec un son direct.
- LOUDNESS : le saut de niveau juste avant 5 est placé plus précisément.
- Bypass aligné à l'échantillon près sur l'effet.

## 2.3.0 (25 déc. 2026)
- Presets dans un dossier : Load User Preset, Save User Preset et Preset Folder (clic sur la barre de presets ou clic droit) enregistrent et chargent autant de presets que voulu dans le dossier choisi, sous-dossiers compris. Un dossier par pédale, ou un seul pour toutes les pédales.
- Les anciens presets User 1 à 9 sont repris automatiquement dans ce dossier.
- Barre de presets : les flèches ◀ ▶ restent toujours affichées, même pendant un réglage, et parcourent les presets d'usine puis ceux du dossier.
- Le menu des presets s'ouvre centré sur la barre.
- L'écran des presets n'est plus jamais vide : le nom du preset reste affiché, suivi de « * » dès qu'un réglage a changé.
- Taille par défaut de la fenêtre : elle est gardée dans tous les cas (projet rouvert, chaîne ou preset rappelé), et les fenêtres déjà ouvertes la suivent.
- Menus communs avec une majuscule à chaque mot.

## 2.2.0 (25 déc. 2026)
- Nouvelle façade : FILTER plus petit et remonté, nouveau petit potard CLIP au centre, nouvel inverseur VOICE à gauche.
- CLIP : dureté de l'écrêtage, à fond par défaut ; il était dans clic droit > Settings.
- VOICE : inverseur à 2 positions, 1 (en haut, par défaut) = voix pleine, 2 (en bas) = grave allégé, médiums et aigu en avant ; il était dans clic droit > Settings en pourcentage. Les projets et presets enregistrés prennent la position la plus proche.
- Son plus juste : position 2 de VOICE, et réglages qui combinent plusieurs potards.
- MIDI Learn aussi sur CLIP et VOICE.
- Écran : noms des réglages avec une majuscule, par ex. « Sustain  64 % », « Voice  2 ».
- Potards, inverseurs et lumières plus nets, surtout à 60 % et sur les écrans Windows à 125 / 150 %, et placés exactement comme sur le design.

## 2.1.0 (24 déc. 2026)
- Son plus juste sur toute la course de chaque potard, avec et sans saturation.
- LOUDNESS : jusqu'à 7,5 dB de plus entre 10 et 45 %, avec une montée de 8 dB entre 47 et 50 %.
- CRUNCH, CLIP, SCOOP : niveau corrigé de 4 à 6 dB quand le Sustain est bas. FILTER : bas de course corrigé de 8,5 dB.
- Presets d'usine : Loudness de Smooth Low Fuzz 6 → 6,5 et Amp Pusher 8 → 9,5, pour garder leur volume.
- Aucun clic au changement brusque de SCOOP.

## 2.0.0 (24 déc. 2026)
- Son entièrement refait : LOUDNESS, SUSTAIN, FILTER, CRUNCH et SCOOP ont de nouvelles courbes.
- CRUNCH : vers la droite = plus compressé ; les anciens projets et presets utilisateur sont convertis.
- VOICE et CLIP : clic droit > Settings, par pas de 25 % (défaut 0 % et 100 %), automatisables.
- Volume : à réglage égal, environ 7 dB plus bas qu'en 1.9.2.
- Presets d'usine réglés à nouveau ; Classic Pickle = tous les potards à midi.
- OCTAVE : niveau recalé sur la fuzz sans octave.
- Processeur : environ 6 % d'un cœur en stéréo (12 à 25 % avant).

## 1.9.2 (20 déc. 2026)
- Nom de fabricant « Nine Hands DSP » au lieu de « NINE HANDS | DSP » : REAPER range désormais le plugin dans le dossier « Nine Hands DSP » (il coupait l'ancien nom au « | » et affichait « NINE HANDS »). Les projets existants retrouvent le plugin normalement.

## 1.9.1 (18 déc. 2026)
- Noise gate sur Light par défaut (au lieu de Off) : nouvelles instances, menu « Light (default) » ; les projets et presets déjà enregistrés gardent leur réglage.
- Potards : aucun flou de mouvement (déjà le cas depuis la 1.9.0, vérifié dans le code nh::Knob).
- Notice 1.9.1 : noise gate Light par défaut.
- Changelog : plus de lignes « Demande ».

## 1.9.0 (18 déc. 2026)
- Fond 1235 x 1800 du design (textes, logo, jacks, footswitch, ombres cuits) ; positions et tailles reprises telles quelles (Layout.h réécrit, tools/make_art.py rangé dans tools/legacy_v1).
- Les 5 potards en nh::Knob (calques Knobsmith : couronne, centre, indicateur tournent ; reflet fixe masqué par couronne + centre ; aucun flou de mouvement, règle du 18 déc. ; bords nets à l’échelle physique Windows), course -135 / +135° ; SCOOP à gauche, CRUNCH à droite comme sur le design.
- Inverseur OCTAVE : 3 images complètes (FAT / off / BRIGHT) dans la même fenêtre, passage par le milieu ~55 ms.
- LED bypass et octave : surcalques lentille + halo verts en fondu ; PICKLE vert quand l'effet est actif ; Glow intensity dose les halos, lentilles toujours pleines.
- Écran : barre de presets et ligne d'état dans la découpe noire, texte vert Poppins 20, sans fondu croisé.
- Footswitch : bouton assombri à l'appui (cuit dans le fond).
- Notice 1.9.0 refaite avec le nouveau visuel (docs/StrongPickle_Notice_FR_v1.9.0.pdf) ; LED vertes, repères 4 et 5 inversés (CRUNCH à droite, SCOOP à gauche).
- Anciens fichiers retirés : glow_yellow*, pickle_glow, led_on, fs_refl, toggle_strip, small_knob_strip ; logo vectoriel plus dessiné (cuit).

## 1.8.0 (18 déc. 2026)
- Repris du NAS : CRUNCH et SCOOP en petits potards continus (CRUNCH de 0 à 100 kΩ, 8,2 kΩ au milieu ; SCOOP en courbe logarithmique ; lissage sans clic ; compensation de volume jusqu'à -7 dB), presets d'usine et presets utilisateur convertis, projets enregistrés convertis (knobsVersion 2).
- Repris de GitHub : menus du menu final (Settings > Noise gate, Learn: Bypass en dernier, Default size, Glow 25-100 %), taille minimale de la fenêtre, footswitch MIDI à verrouillage fixe, pas de chargement de preset par Program Change.
- Version 1.8.0 : deux versions différentes portaient le numéro 1.6.0 (GitHub et NAS).
- À savoir : une automation REAPER de CRUNCH ou SCOOP enregistrée avant la 1.6 (interrupteur) se lit maintenant comme un potard (valeur 1 = 10).

## 1.6.0 (9 déc. 2026)
- CRUNCH et SCOOP : petits potards à la place des inverseurs, avec le potard fourni (filmstrip Knobsmith « Pickle Scoop », 128 images, -135 / +135°, lumière en haut à gauche à 45°) ; flou de mouvement pendant la rotation ; graduations crème, ombre de contact et ombre portée à 45° vers le bas à droite dans le fond.
- Audio continu : CRUNCH = résistance à courbe log 0 → 100 k en série avec les diodes des deux étages d'écrêtage (0 = classique compressé, midi = 8,2 k = ancien inverseur en haut, 10 = fuzz brute), niveau rattrapé au-delà de midi (−7 dB à fond) ; SCOOP = tone stack interpolé (0 = médiums plats 12 k / 47 k, midi = classique 39 k / 22 k, 10 = creux profond 22 nF / 2,2 nF), Filter toujours actif ; réglages lissés, sans clic.
- Paramètres crunch / scoop 0-10 (affichés en %), MIDI Learn continu (CC 14 bits, pédale d'expression) ; anciens projets et presets utilisateur convertis au même son (bas = 0 / 50 %, haut = 50 / 100 %) ; presets d'usine inchangés à l'oreille.
- Anti-scintillement : la ligne d'état remplace le nom du preset sans fondu croisé.
- JUCE 8.0.15 téléchargé en archive zip (plus de git) ; COMPILER_Windows.bat nettoie une configuration ratée ; README et notice : compilation locale.
- Notice 1.6.0 (docs/StrongPickle_Notice_FR_v1.6.0.pdf).

## 1.5.3 (état au 30 nov. 2026)
- CHANGELOG créé le 30 nov. 2026 ; à compléter à chaque demande de modification.

## Historique antérieur (repris du README)

- v1.1.0 : clic droit > Plugin size > Default size (new windows) : taille par défaut des nouvelles fenêtres au choix, comme dans Octopus
- v1.2.0 : fuzz refaite au niveau des composants (`PickleCircuit.h` : 2N3904, 1N914, condensateurs et tone stack réels, résolution à chaque échantillon) : plus de pompage ni de compression artificielle, plus de gain, grave réduit avant l'écrêtage (fuzz définie) ; CRUNCH = 8,2 k en série avec les diodes ; « PICKLE » allumé exactement aligné sur les lettres éteintes
- v1.2.1 : plus de définition, moins de bave : liaisons des étages d'écrêtage 150 / 100 nF (au lieu de 220 / 150 nF), condensateur Miller 330 pF (au lieu de 470 pF)
- v1.2.2 : preset 12 « 7 Words »
- v1.2.3 : « PICKLE » allumé dessiné à partir d'une copie allumée du fond, mise à l'échelle exactement comme le fond : plus aucun décalage entre allumé et éteint, quelles que soient la taille de la fenêtre et l'échelle d'affichage de Windows
- v1.2.4 : jack OUT (gauche) ramené exactement à la taille du jack IN (droite), même hauteur, toujours contre le bord du boîtier
- v1.3.0 : inverseur OCTAVE (octave au-dessus : déphaseur + redresseur Schottky avant la fuzz, à 4x), CC 26, preset 13 « Octave Lead »
- v1.3.1 : plus aucune assignation MIDI par défaut (CC 20-26 retirés, y compris ceux enregistrés dans les anciens projets) ; MIDI Learn sur chaque commande, « Clear all MIDI assignments »
- v1.4.0 : motif du cornichon sur la coque (design fourni, trait crème redessiné net) ; inverseur OCTAVE à 3 positions : haut = Fat (15 nF), milieu = off, bas = Bright (1 nF)
- v1.4.1 : motif du cornichon redessiné depuis le dessin seul (complet, réduit de 12 %, descendu ~3 mm) ; inverseur OCTAVE à la hauteur de la LED (OCTAVE à droite) avec sa LED jaune à gauche (halo sur la façade) ; FUZZ plus gros ; graduations des potards nettes ; peinture et ombres refaites autour des inverseurs ; étiquettes dégagées et plus lisibles
- v1.4.2 : plus aucun CC MIDI assigné par défaut (tout passe par le MIDI Learn) ; anciens projets : la table MIDI n'est vidée que si elle n'avait jamais été modifiée
- v1.5.0 : refonte du visuel au format 1235 x 1800 (pièces photo du kit : potards, inverseurs recalés sans décalage, LED, footswitch, jacks ; cornichon vectoriel ; textes, graduations et logo NINE HANDS | DSP en vectoriel, PICKLE vert vectoriel ; écran et barre de presets de 800 px) ; menus clic droit au design d'Octopus
- v1.5.1 : menu clic droit ouvert à l'endroit du clic (règle des menus NINE HANDS | DSP) ; notice en français uniquement, nouvelle page de garde
- v1.5.2 : plus d'ombre autour du jack de gauche (OUT)
- v1.5.3 : barre de presets et ligne d'état au même endroit (une seule pastille, fondu croisé), texte agrandi
