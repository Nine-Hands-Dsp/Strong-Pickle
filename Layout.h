// Strong Pickle 1.9 - design v017 (dossier d'integration « Strong-Pickle_UI_Integration », design/source/ui_v017/)
// Repere 617.5 x 900 pt = fond 1235 x 1800 px / 2. Positions reprises telles quelles du mockup (Layout_new.h / layout_meta.json).
// Textes, logo, jacks, footswitch, ombres et occlusion sont CUITS dans background.png : le code ne dessine que
// les potards, l'inverseur OCTAVE, les LED allumees, PICKLE allume et le texte de l'ecran.
// (ecrit a la main : tools/legacy_v1/make_art.py ne sert plus)
#pragma once
#include <juce_graphics/juce_graphics.h>
namespace layout
{
    constexpr float frameW = 617.50f, frameH = 900.00f;

    // 5 potards, meme course -135 / +135 deg. Ordre = parametres du processeur : loudness, sustain, filter, crunch, scoop
    // (sur la facade : SCOOP a gauche, CRUNCH a droite). knobDraw = cote du carre de dessin de l'image 800 x 800 (792 px visibles).
    const juce::Point<float> knobPos[5] = { { 163.125f, 138.000f }, { 454.375f, 138.000f }, { 308.750f, 283.000f },
                                            { 454.375f, 327.000f }, { 163.125f, 327.000f } };
    const float knobR[5]    = { 65.00f, 65.00f, 47.50f, 32.50f, 32.50f };
    const float knobDraw[5] = { 131.313f, 131.313f, 95.960f, 65.656f, 65.656f };
    const int   knobSet[5]  = { 0, 0, 0, 1, 1 };          // 0 = potard « Pickle » (couronne blanche), 1 = « Pickle Scoop »

    // inverseur OCTAVE : fenetre 74 x 148 px a (937, 1256) -> 3 images completes (haut = FAT, milieu = off, bas = BRIGHT)
    const juce::Rectangle<float> octSwitchWin { 468.50f, 628.00f, 37.00f, 74.00f };
    const juce::Point<float> octavePos { 486.875f, 665.000f };

    // LED (centres) et surcalques « lentille allumee + halo » 280 x 280 px
    const juce::Point<float> ledPos { 308.750f, 665.000f }, octLedPos { 422.500f, 665.000f };
    const float ledVisibleR = 12.50f;
    const juce::Rectangle<float> glowRect { 238.500f, 595.000f, 140.000f, 140.000f }, octGlowRect { 352.500f, 595.000f, 140.000f, 140.000f };

    // PICKLE allume : surcalque 640 x 215 px a (300, 1055)
    const juce::Rectangle<float> pickleGlowRect { 150.000f, 527.500f, 320.000f, 107.500f };

    // footswitch hexagonal (cuit dans le fond) : boite et bouton rond (assombri a l'appui)
    const juce::Point<float> fsPos { 308.770f, 765.000f }; const float footR = 37.25f;
    const juce::Rectangle<float> fsRect { 251.010f, 715.000f, 115.520f, 100.000f };

    // ecran (decoupe noire cuite) : barre de presets et ligne d'etat au meme endroit
    const juce::Rectangle<float> screenRect { 129.875f, 453.000f, 357.750f, 34.000f };
    const juce::Rectangle<float> screenVisibleRect { 130.625f, 453.750f, 356.250f, 32.500f };
    const juce::Rectangle<float> statusRect = screenVisibleRect, presetRect = screenVisibleRect;

    const juce::Rectangle<float> boxRect { 17.50f, 0.00f, 582.50f, 900.00f };
    const float jackY = 470.00f;
}
