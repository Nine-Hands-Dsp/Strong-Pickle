#pragma once

#include "PluginProcessor.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include "Layout.h"
#include "NineHandsMenu.h"
#include "NineHandsWindow.h"
#include "NHKnob.h"

//==============================================================================
// Inverseurs (design v018) : images completes posees exactement dans la meme fenetre (74 x 148 px du fond).
// OCTAVE : haut = FAT, milieu = off, bas = BRIGHT. VOICE : haut = 1, bas = 2. Passage haut <-> bas par le milieu ~55 ms.
//==============================================================================
class LeverSwitch : public juce::Component
{
public:
    explicit LeverSwitch (juce::RangedAudioParameter& p, bool threePos = false);
    void paint (juce::Graphics&) override;
    bool hitTest (int x, int y) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;
    void tick (double nowMs);
    void setWindow (juce::Rectangle<float> r);              // place exacte dans la fenetre (fractions de pixel comprises)
    void rebuild (float scale);                             // images reduites une fois a la taille de l'ecran (timer)
    juce::Image images[3];                   // 0 = bas (BRIGHT / 2), 1 = milieu (off / passage), 2 = haut (FAT / 1)
    std::function<void()> onRightClick, onUserChange;

private:
    int frameOf (float v) const;
    float valueOf (int frame) const;
    void moveTo (int newFrame);
    const bool three;
    juce::Image fitted[3];
    juce::Rectangle<float> drawRect;
    juce::ParameterAttachment attachment;
    int frame = 0, shownFrame = 0, targetFrame = 0;     // positions : 0 = bas, 1 = milieu, 2 = haut
    double transitionUntil = 0.0;
};

//==============================================================================
// Footswitch (cuit dans le fond du design) : fonctionnement d'Echoflex ; bouton rond assombri a l'appui.
//==============================================================================
class FootSwitchArea : public juce::Component
{
public:
    explicit FootSwitchArea (juce::RangedAudioParameter& p);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    bool hitTest (int x, int y) override;
    std::function<void()> onRightClick, onUserChange;
private:
    bool value = false, pressed = false;
    juce::ParameterAttachment attachment;
};


//==============================================================================
class PickleAudioProcessorEditor : public juce::AudioProcessorEditor,
                                   private juce::Timer
{
public:
    explicit PickleAudioProcessorEditor (PickleAudioProcessor&);
    ~PickleAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void parentHierarchyChanged() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;

    // Repere du fond (pedale plein cadre, image 1235 x 1800 px / 2). Hauteurs de fenetre des pedales simples :
    // taille par defaut = taille minimale 493 px (« 60 % »), 100 % = 958 px, jusqu'a 150 %.
    static constexpr float baseW = layout::frameW;
    static constexpr float baseH = layout::frameH;
    static constexpr int defaultH = 493;
    static constexpr int refH = 958;
    static constexpr int maxH = refH * 3 / 2;

    void setScaledHeight (int h);
    void forceRenderScale (float sc) { forcedScale = sc; for (auto& k : knobs) if (k) k->setForcedScale (sc); rebuildCaches (sc); }   // captures (outil de rendu)
    static constexpr int numSizes = 3;          // 60 % (defaut) / 75 % / 100 %
    static int sizeHeight (int idx);
    void showStatus();
    void openMainMenu() { showContextMenu(); }  // outil de rendu (capture du menu)

private:
    void timerCallback() override;
    void useSoftwareRenderer();
    void visibilityChanged() override;
    void askRepaint (juce::Rectangle<int> r);
    void showContextMenu (int learnIdx = -1);
public:
    juce::PopupMenu buildContextMenu (int learnIdx = -1);   // menu clic droit (aussi pour l'outil de controle des menus)
    void setGlowPercent (int pc);                            // clic droit > Glow intensity
private:
    void handleMidiMenu (int r);
    void showPresetMenu();
    void stepPreset (int delta);
    void say (const juce::String&);                         // message bref a la place du nom du preset
    void rebuildCaches (float scale = 0.0f);
    float physicalScale() const;
    juce::Rectangle<int> scaled (juce::Rectangle<float> r) const;
    juce::String buildStatusLine() const;
    juce::String buildPresetLine() const;
    void drawGlows (juce::Graphics&);
    void drawStatus (juce::Graphics&);
    void drawPresetBar (juce::Graphics&);

    PickleAudioProcessor& proc;
    NineHandsMenu::MenuLnf menuLnf;
    NineHandsWindow::HostLock hostLock;    // fenetre du DAW : jamais sous 60 %, jamais au-dela de 150 %
    NineHandsWindow::SizeKeeper sizeKeeper;
    NineHandsPresets::Menus userPresets { proc.presets, *this, [this] (const juce::String& s) { say (s); } };

    juce::Image background, bgScaled, ledGlow, ledGlowS, octGlow, octGlowS, pickleGlow, pickleGlowS;
    int cacheW = 0, cacheH = 0;
    float cacheScale = 0.0f, forcedScale = 0.0f, paintScale = 1.0f;
    int resizeSettle = 0;
    void* lastPeer = nullptr;
    double lastPaintMs = 0.0, repaintAskedMs = 0.0, lastScaleCheckMs = 0.0, lastRendererCheckMs = 0.0;
    juce::Typeface::Ptr labelFace, boldFace, lightFace, regularFace;

    // 6 potards nh::Knob (loudness, sustain, filter, crunch, scoop, clip)
    std::unique_ptr<nh::Knob> knobs[PickleAudioProcessor::numRamped];
    LeverSwitch octaveSwitch, voiceSwitch;
    FootSwitchArea footswitch;

    float ledLevel = 0.0f, drawnLed = -1.0f;
    int glowPc = 100;                      // clic droit > Glow intensity : halos (LED, PICKLE), 25 a 100 %, settings.xml
    double lastGlowReadMs = 0.0;
    float glowAmt() const { return (float) glowPc / 100.0f; }
    float octLedLevel = 0.0f, drawnOctLed = -1.0f;
    int lastChanged = -1;
    float statusAlpha = 0.0f, drawnStatus = -1.0f;
    double statusUntil = 0.0;
    juce::String lastLine1, lastPreset;
    juce::String learnLine;
    double learnLineUntil = 0.0;
    float lastValues[16];
    int lastPresetCounter = 0, lastMidiCount = 0, midiFlash = 0;
    int hoverZone = 0, drawnHover = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PickleAudioProcessorEditor)
};
