// Strong Pickle - nouveau design (Pickle_Case_render v018, mockup Pickle_Mockup_Design_v004) - constantes de reference pour l'integration
// Repere identique a Layout.h : 617.5 x 900.0 points = fond 1235 x 1800 px / 2.  (pt = px / 2)
// ATTENTION : fichier de REFERENCE genere a partir du mockup, pas du script tools/make_art.py.
// Texte, logo et jacks sont CUITS dans background.png : texts[], ticks[], pickleText, logoPos sont a desactiver (voir README).
#pragma once
#include <juce_graphics/juce_graphics.h>
namespace layout
{
constexpr float frameW = 617.50f, frameH = 900.00f;

// 6 POTARDS, meme course (-135 a +135 deg) pour tous. Ordre : loudness, sustain, filter, scoop, crunch, clip
// (SCOOP a gauche, CRUNCH a droite : inversion voulue ; CLIP = nouveau potard sous FILTER)
// knobPos = centre du potard (= pivot) ; knobR = rayon visible du chapeau ; knobDraw = COTE du carre dans lequel dessiner l'image 800 x 800
// (792 px visibles sur 800 : on dessine donc a knobR*2*800/792, PAS a 2*knobR) ; knobSet : 0 = Pickle (avec couronne blanche), 1 = Pickle Scoop (sans couronne blanche)
const juce::Point<float> knobPos[6] = { { 163.125f, 138.000f }, { 454.375f, 138.000f }, { 308.750f, 218.565f }, { 163.125f, 327.000f }, { 454.375f, 327.000f }, { 308.750f, 361.815f } };
const float knobR[6]    = { 65.00f, 65.00f, 40.00f, 32.50f, 32.50f, 32.50f };
const float knobDraw[6] = { 131.313f, 131.313f, 80.808f, 65.656f, 65.656f, 65.656f };
const int   knobSet[6]  = { 0, 0, 0, 1, 1, 1 };
constexpr float knobAngleMinDeg = -135.0f, knobAngleMaxDeg = 135.0f;     // 0 deg = 12 h, sens horaire positif

// inverseur OCTAVE (droite) 3 positions : 3 images completes (haut = FAT, milieu = off, bas = BRIGHT). Image = 33.5 x 70.5 pt a (470.125, 629.75)
const juce::Point<float> octavePos { 486.875f, 665.000f };
const juce::Rectangle<float> octSwitchRect { 470.125f, 629.750f, 33.500f, 70.500f };
// inverseur VOICE (gauche) 2 positions : 2 images completes (haut = 1 = defaut, bas = 2). Image = 33.5 x 70.5 pt a (113.875, 629.75)
const juce::Point<float> voicePos { 130.625f, 665.000f };
const juce::Rectangle<float> voiceSwitchRect { 113.875f, 629.750f, 33.500f, 70.500f };

// LEDs : lentille 53 px (26.5 pt) dont 50 px visibles (anneau de decoupe noir par-dessus)
const juce::Point<float> ledPos { 308.750f, 665.000f }, octLedPos { 422.500f, 665.000f }; const float ledS = 26.50f, ledVisibleR = 12.50f;
const juce::Rectangle<float> glowRect { 238.500f, 595.000f, 140.000f, 140.000f }, octGlowRect { 352.500f, 595.000f, 140.000f, 140.000f };   // surcalques led_*_on_glow.png

// footswitch hexagonal (boite 115.52 x 100 pt) ; bouton rond r = 37.25 pt (anneau 38.25) pour l'assombrissement a l'appui
const juce::Point<float> fsPos { 308.770f, 765.000f }; const float footR = 37.25f;
const juce::Rectangle<float> fsRect { 251.010f, 715.000f, 115.520f, 100.000f };

// ecran preset : UNE seule pastille (barre de presets et ligne d'etat au meme endroit). Decoupe noire pure, rayon 17 pt, visible = rect - 0.75 pt de chaque cote
const juce::Rectangle<float> screenRect { 129.875f, 453.000f, 357.750f, 34.000f };
const juce::Rectangle<float> statusRect = screenRect, presetRect = screenRect;
const juce::Rectangle<float> screenVisibleRect { 130.625f, 453.750f, 356.250f, 32.500f }; const float screenCorner = 16.25f;
const float statusFont = 15.00f, presetFont = 15.00f;                       // PROPOSITION : a ajuster

const juce::Rectangle<float> boxRect { 17.50f, 0.00f, 582.50f, 900.00f };  // silhouette du boitier (sans jacks)
const juce::Rectangle<float> pickleGlowRect { 166.0f, 535.5f, 285.5f, 90.0f };   // emprise des lettres PICKLE
const float jackY = 470.00f;                                                // jacks cuits dans le fond : 17.5 x 105 pt de chaque cote
}
