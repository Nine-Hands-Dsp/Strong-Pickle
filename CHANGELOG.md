# StrongPickle – historique des modifications

## 2.1.0 (24 déc. 2026)
- Moteur recalé sur deux analyses Klone de la Gherkin Fuzz MkII de Genome, 23 déc. 20h55 (Sustain à 5, son saturé) et 24 déc. 13h52 (Sustain à 0, son non saturé, 204 essais sur 204 stables) : chaque potard est maintenant juste avec et sans saturation.
- Écart moyen sur 222 réglages mesurés, 2.0.0 puis 2.1.0 : niveau 1,6 puis 0,2 dB ; spectre 2,1 puis 0,9 dB. Sur 4 réglages au hasard jamais utilisés pour le calage : niveau 3,2 puis 0,6 dB ; spectre 6,3 puis 1,4 dB.
- LOUDNESS : loi exacte de la pédale mesurée (2.0.0 : jusqu'à 7,5 dB trop bas entre 10 et 45 %), avec sa montée de 8 dB entre 47 et 50 %.
- CRUNCH, CLIP, SCOOP : niveau juste quand le Sustain est bas (écarts de 4 à 6 dB en 2.0.0). FILTER : bas de course corrigé (8,5 dB).
- SUSTAIN : 0 à 5 et 5 à 10 mesurés sur toute la course ; bandes extrêmes (sous 63 Hz, au-dessus de 6 kHz) corrigées.
- Structure : 1er et 3e écrêtages plus francs, passe-bas 2e ordre après le dernier écrêtage, passe-bas raides de FILTER et SCOOP non cumulés (combinaisons de potards justes).
- Presets d'usine : Loudness de Smooth Low Fuzz 6 → 6,5 et Amp Pusher 8 → 9,5, pour garder leur volume.
- Aucun clic au changement brusque de SCOOP (lissage 28 ms, filtres recalculés tous les 4 échantillons pendant un mouvement).
- Reste : sur l'enregistrement de guitare, le détail de la distorsion entre 2 et 4 kHz est un peu moins proche qu'en 2.0.0 (cohérence 0,83 à 0,94 contre 0,94 à 0,98), le spectre y restant à moins de 1 dB. Voice : une seule position mesurée (10), positions intermédiaires interpolées.
- Notice 2.1.0.

## 2.0.0 (24 déc. 2026)
- Son entièrement refait : nouveau moteur (PickleDSP.h, valeurs dans PickleCalib.h) calé sur la Gherkin Fuzz MkII de Genome, clone de la Swollen Pickle MkII, d'après l'analyse Klone du 23 déc. 20h55. L'ancien modèle par composants (PickleCircuit.h) est retiré.
- Mesures : 153 essais valides gardés ; les essais figés à −400 cents de Genome sont écartés. Écart moyen après calage : 1,8 dB sur le spectre, 0,1 dB sur le niveau. Sur la guitare, hors des passages utilisés pour le calage : cohérence de 0,94 à 1,00 et spectre à moins de 1 dB (100 Hz à 4 kHz).
- LOUDNESS, SUSTAIN, FILTER, CRUNCH et SCOOP : courbes de la pédale, mêmes positions = même son.
- CRUNCH dans le sens de la pédale (droite = plus compressé) ; anciens projets et presets utilisateur convertis (knobsVersion 3).
- VOICE et CLIP, réglages internes de la MkII : clic droit > Settings, par pas de 25 % (défaut 0 % et 100 %), automatisables.
- Volume : à réglage égal, environ 7 dB plus bas qu'en 1.9.2 (niveau de la pédale mesurée).
- Presets d'usine réglés à nouveau pour le nouveau moteur ; Classic Pickle = tous les potards à midi.
- OCTAVE : même circuit, niveau recalé sur la fuzz sans octave.
- Processeur : environ 6 % d'un cœur en stéréo (12 à 25 % avant).
- Extrapolé, faute de mesure valide : Sustain sous 20 % et au-dessus de 75 %, Loudness sous 7 % et au-dessus de 90 %, Crunch sous 30 %, Clip sous 10 %, positions intermédiaires de Voice. Combinaisons de plusieurs potards : déduites des mesures potard par potard.
- Outils de calage dans tools/klone_fit.
- Notice 2.0.0.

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
- CRUNCH et SCOOP : petits potards (comme sur la Swollen Pickle MkII) à la place des inverseurs, avec le potard fourni (filmstrip Knobsmith « Pickle Scoop », 128 images, -135 / +135°, lumière en haut à gauche à 45°) ; flou de mouvement pendant la rotation ; graduations crème, ombre de contact et ombre portée à 45° vers le bas à droite dans le fond.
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
- v1.2.2 : preset 12 « 7 Words » (son de l'intro de *7 Words*, Deftones)
- v1.2.3 : « PICKLE » allumé dessiné à partir d'une copie allumée du fond, mise à l'échelle exactement comme le fond : plus aucun décalage entre allumé et éteint, quelles que soient la taille de la fenêtre et l'échelle d'affichage de Windows
- v1.2.4 : jack OUT (gauche) ramené exactement à la taille du jack IN (droite), même hauteur, toujours contre le bord du boîtier
- v1.3.0 : inverseur OCTAVE (octave au-dessus d'après la Fulltone Ultimate Octave : déphaseur + redresseur Schottky avant la fuzz, à 4x), CC 26, preset 13 « Octave Lead »
- v1.3.1 : plus aucune assignation MIDI par défaut (CC 20-26 retirés, y compris ceux enregistrés dans les anciens projets) ; MIDI Learn sur chaque commande, « Clear all MIDI assignments »
- v1.4.0 : motif du cornichon sur la coque (design fourni, trait crème redessiné net) ; inverseur OCTAVE à 3 positions comme l'Ultimate Octave : haut = Fat (15 nF), milieu = off, bas = Bright (1 nF)
- v1.4.1 : motif du cornichon redessiné depuis le dessin seul (complet, réduit de 12 %, descendu ~3 mm) ; inverseur OCTAVE à la hauteur de la LED (OCTAVE à droite) avec sa LED jaune à gauche (halo sur la façade) ; FUZZ plus gros ; graduations des potards nettes ; peinture et ombres refaites autour des inverseurs ; étiquettes dégagées et plus lisibles
- v1.4.2 : plus aucun CC MIDI assigné par défaut (tout passe par le MIDI Learn) ; anciens projets : la table MIDI n'est vidée que si elle n'avait jamais été modifiée
- v1.5.0 : refonte du visuel au format 1235 x 1800 (pièces photo du kit : potards, inverseurs recalés sans décalage, LED, footswitch, jacks ; cornichon vectoriel ; textes, graduations et logo NINE HANDS | DSP en vectoriel, PICKLE vert vectoriel ; écran et barre de presets de 800 px) ; menus clic droit au design d'Octopus
- v1.5.1 : menu clic droit ouvert à l'endroit du clic (règle des menus NINE HANDS | DSP) ; notice en français uniquement, nouvelle page de garde
- v1.5.2 : plus d'ombre autour du jack de gauche (OUT)
- v1.5.3 : barre de presets et ligne d'état au même endroit (une seule pastille, fondu croisé), texte agrandi
