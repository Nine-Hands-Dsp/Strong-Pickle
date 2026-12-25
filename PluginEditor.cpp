#include "PluginEditor.h"
#include "BinaryData.h"
#include "Layout.h"
#include "WigaWindowSize.h"

using namespace juce;

namespace
{
    // repere 617,5 x 900 (fond 1235 x 1800 / 2), positions du design v018 dans Layout.h.
    // Barre de presets et ligne d'etat AU MEME ENDROIT : dans la decoupe noire de l'ecran (cuite dans le fond).
    const Rectangle<float> barRect = layout::screenVisibleRect;
    const Rectangle<float> statusRect = barRect;
    const Rectangle<float> presetRect = barRect;
    const float barFont = 20.0f;             // texte de l'ecran (presets et ligne d'etat a la meme taille)

    const Colour screenInk (0xff9dff6e);     // texte de l'ecran : vert PICKLE lumineux sur la decoupe noire
    const Colour menuAccent (0xff8ee06a);   // pastille des en-tetes de menu (vert PICKLE)

    const char* const valueIds[] = { "loudness", "sustain", "filter", "crunch", "scoop", "clip", "active", "gate", "octave", "voice" };   // potards d'abord (index = commande)
    constexpr int numValueIds = 10;
}

//==============================================================================
// INVERSEUR
//==============================================================================
LeverSwitch::LeverSwitch (RangedAudioParameter& p, bool threePos)
    : three (threePos),
      attachment (p, [this] (float v)
                  {
                      const int nf = frameOf (v);
                      if (nf != frame)
                      {
                          const bool jump = std::abs (nf - frame) == 2;
                          frame = targetFrame = nf;
                          shownFrame = jump ? 1 : nf;                  // bas <-> haut : position du milieu ~55 ms
                          transitionUntil = Time::getMillisecondCounterHiRes() + 55.0;
                          repaint();
                      }
                  })
{
    attachment.sendInitialUpdate();
    shownFrame = targetFrame = frame;
    setMouseCursor (MouseCursor::PointingHandCursor);
}

int LeverSwitch::frameOf (float v) const
{
    if (! three) return v > 0.5f ? 0 : 2;                   // VOICE : 1 = haut, 2 = bas
    const int i = roundToInt (v);
    return i == 1 ? 2 : (i == 2 ? 0 : 1);                   // Fat = haut, Bright = bas, Off = milieu
}

float LeverSwitch::valueOf (int f) const
{
    if (! three) return f == 0 ? 1.0f : 0.0f;
    return f == 2 ? 1.0f : (f == 0 ? 2.0f : 0.0f);
}

void LeverSwitch::tick (double now)
{
    if (shownFrame != targetFrame && now >= transitionUntil) { shownFrame = targetFrame; repaint(); }
}

void LeverSwitch::paint (Graphics& g)
{
    const int i = jlimit (0, 2, shownFrame);
    const auto& img = fitted[i].isValid() ? fitted[i] : images[i];
    if (! img.isValid()) return;
    g.setImageResamplingQuality (Graphics::highResamplingQuality);
    g.setOpacity (1.0f);
    // meme rectangle de destination pour les trois images (fenetre 74 x 148 px du fond) : aucun decalage
    g.drawImage (img, drawRect);
}

void LeverSwitch::setWindow (Rectangle<float> r)
{
    const auto b = r.getSmallestIntegerContainer();
    drawRect = r - b.getPosition().toFloat();
    setBounds (b);
}

void LeverSwitch::rebuild (float sc)
{
    for (int i = 0; i < 3; ++i)
        fitted[i] = nh::fitImage (images[i], roundToInt (drawRect.getWidth() * sc), roundToInt (drawRect.getHeight() * sc));
    repaint();
}

bool LeverSwitch::hitTest (int x, int y)
{
    return getLocalBounds().reduced (getWidth() / 10, 0).contains (x, y);
}

void LeverSwitch::moveTo (int nf)
{
    nf = jlimit (0, 2, nf);
    if (nf == frame) return;
    attachment.setValueAsCompleteGesture (valueOf (nf));
    if (onUserChange) onUserChange();
}

void LeverSwitch::mouseDown (const MouseEvent& e)
{
    if (e.mods.isPopupMenu()) { if (onRightClick) onRightClick(); return; }
    if (! three) { moveTo (frame == 0 ? 2 : 0); return; }
    moveTo (e.y < getHeight() / 2 ? frame + 1 : frame - 1); // moitie haute = un cran vers le haut
}

void LeverSwitch::mouseWheelMove (const MouseEvent&, const MouseWheelDetails& w)
{
    if (std::abs (w.deltaY) <= 0.0f) return;
    if (! three) moveTo (w.deltaY > 0 ? 2 : 0);
    else         moveTo (frame + (w.deltaY > 0 ? 1 : -1));
}

//==============================================================================
// FOOTSWITCH (fonctionnement d'Echoflex)
//==============================================================================
FootSwitchArea::FootSwitchArea (RangedAudioParameter& p)
    : attachment (p, [this] (float v) { value = v > 0.5f; repaint(); })
{
    attachment.sendInitialUpdate();
    setMouseCursor (MouseCursor::PointingHandCursor);
}

bool FootSwitchArea::hitTest (int x, int y)
{
    const auto c = getLocalBounds().toFloat().getCentre();
    return c.getDistanceFrom ({ (float) x, (float) y }) <= (float) getHeight() * 0.5f;     // hexagone : cercle inscrit
}

void FootSwitchArea::paint (Graphics& g)
{
    const auto b = getLocalBounds().toFloat();
    if (pressed)
    {
        const float r = b.getHeight() * (layout::footR / layout::fsRect.getHeight());
        const auto c = b.getCentre();
        g.setColour (Colours::black.withAlpha (0.25f));
        g.fillEllipse (c.x - r, c.y - r, r * 2.0f, r * 2.0f);
    }
}

void FootSwitchArea::mouseDown (const MouseEvent& e)
{
    if (e.mods.isPopupMenu()) { if (onRightClick) onRightClick(); return; }
    pressed = true;
    repaint();
    attachment.setValueAsCompleteGesture (value ? 0.0f : 1.0f);
    if (onUserChange) onUserChange();
}

void FootSwitchArea::mouseUp (const MouseEvent& e)
{
    if (e.mods.isPopupMenu()) return;
    pressed = false;
    repaint();
}

//==============================================================================
// EDITEUR
//==============================================================================
PickleAudioProcessorEditor::PickleAudioProcessorEditor (PickleAudioProcessor& p)
    : AudioProcessorEditor (&p), proc (p),
      octaveSwitch (*p.apvts.getParameter ("octave"), true),
      voiceSwitch  (*p.apvts.getParameter ("voice"), false),
      footswitch   (*p.apvts.getParameter ("active"))
{
    background = ImageCache::getFromMemory (BinaryData::background_png, BinaryData::background_pngSize);
    ledGlow    = ImageCache::getFromMemory (BinaryData::led_bypass_on_glow_png, BinaryData::led_bypass_on_glow_pngSize);
    octGlow    = ImageCache::getFromMemory (BinaryData::led_octave_on_glow_png, BinaryData::led_octave_on_glow_pngSize);
    pickleGlow = ImageCache::getFromMemory (BinaryData::pickle_glow_green_png, BinaryData::pickle_glow_green_pngSize);
    octaveSwitch.images[0] = ImageCache::getFromMemory (BinaryData::octave_switch_bottom_png, BinaryData::octave_switch_bottom_pngSize);
    octaveSwitch.images[1] = ImageCache::getFromMemory (BinaryData::octave_switch_mid_png, BinaryData::octave_switch_mid_pngSize);
    octaveSwitch.images[2] = ImageCache::getFromMemory (BinaryData::octave_switch_top_png, BinaryData::octave_switch_top_pngSize);
    voiceSwitch.images[0] = ImageCache::getFromMemory (BinaryData::voice_switch_bottom_png, BinaryData::voice_switch_bottom_pngSize);
    voiceSwitch.images[1] = octaveSwitch.images[1];          // passage ~55 ms : meme piece, bouton au milieu
    voiceSwitch.images[2] = ImageCache::getFromMemory (BinaryData::voice_switch_top_png, BinaryData::voice_switch_top_pngSize);
    labelFace   = Typeface::createSystemTypefaceFor (BinaryData::PoppinsMedium_ttf, BinaryData::PoppinsMedium_ttfSize);
    boldFace    = Typeface::createSystemTypefaceFor (BinaryData::PoppinsBold_ttf, BinaryData::PoppinsBold_ttfSize);
    lightFace   = Typeface::createSystemTypefaceFor (BinaryData::PoppinsLight_ttf, BinaryData::PoppinsLight_ttfSize);
    regularFace = Typeface::createSystemTypefaceFor (BinaryData::PoppinsRegular_ttf, BinaryData::PoppinsRegular_ttfSize);
    menuLnf.f = { regularFace, labelFace, boldFace };
    glowPc = NineHandsGlow::percent (JucePlugin_Name);

    // 6 potards nh::Knob (skill potards-nine-hands-dsp) : calques Knobsmith du design, course -135 / +135 deg.
    // Index des commandes = learnDef du processeur (potards, puis lFoot, lOctave, lVoice)
    nh::Knob::Layers sets[2];
    sets[0].crown     = ImageCache::getFromMemory (BinaryData::pickle_couronne_png,   BinaryData::pickle_couronne_pngSize);
    sets[0].cap       = ImageCache::getFromMemory (BinaryData::pickle_centre_png,     BinaryData::pickle_centre_pngSize);
    sets[0].marker    = ImageCache::getFromMemory (BinaryData::pickle_indicateur_png, BinaryData::pickle_indicateur_pngSize);
    sets[0].highlight = ImageCache::getFromMemory (BinaryData::pickle_reflet_png,     BinaryData::pickle_reflet_pngSize);
    sets[1].crown     = ImageCache::getFromMemory (BinaryData::scoop_couronne_png,    BinaryData::scoop_couronne_pngSize);
    sets[1].cap       = ImageCache::getFromMemory (BinaryData::scoop_centre_png,      BinaryData::scoop_centre_pngSize);
    sets[1].marker    = ImageCache::getFromMemory (BinaryData::scoop_indicateur_png,  BinaryData::scoop_indicateur_pngSize);
    sets[1].highlight = ImageCache::getFromMemory (BinaryData::scoop_reflet_png,      BinaryData::scoop_reflet_pngSize);
    for (int i = 0; i < PickleAudioProcessor::numRamped; ++i)
    {
        nh::Knob::Style st;
        st.shadowOffset = { 0.0f, 0.0f };          // ombres cuites dans le fond
        knobs[i] = std::make_unique<nh::Knob> (*proc.apvts.getParameter (PickleAudioProcessor::rampedId (i)), sets[layout::knobSet[i]], st);
        knobs[i]->setMouseCursor (MouseCursor::PointingHandCursor);
        knobs[i]->onRightClick = [this, i] (const MouseEvent&) { showContextMenu (i); };
        knobs[i]->onUserChange = [this] { proc.currentPreset = -1; };
        addAndMakeVisible (*knobs[i]);
    }

    octaveSwitch.onRightClick = [this] { showContextMenu (PickleAudioProcessor::lOctave); };
    octaveSwitch.onUserChange = [this] { proc.currentPreset = -1; };
    addAndMakeVisible (octaveSwitch);
    voiceSwitch.onRightClick = [this] { showContextMenu (PickleAudioProcessor::lVoice); };
    voiceSwitch.onUserChange = [this] { proc.currentPreset = -1; };
    addAndMakeVisible (voiceSwitch);
    footswitch.onRightClick = [this] { showContextMenu (PickleAudioProcessor::lFoot); };
    footswitch.onUserChange = [this] { proc.currentPreset = -1; };
    addAndMakeVisible (footswitch);

    for (int i = 0; i < numValueIds; ++i) lastValues[i] = proc.raw (valueIds[i]);
    lastPresetCounter = proc.presetCounter.load();
    lastMidiCount = proc.midiCounter.load();
    ledLevel = proc.rawAt (PickleAudioProcessor::rActive) > 0.5f ? 1.0f : 0.0f;
    octLedLevel = (ledLevel > 0.5f && roundToInt (proc.rawAt (PickleAudioProcessor::rOctave)) != 0) ? 1.0f : 0.0f;

    // Taille par defaut = taille minimale (impossible de reduire en dessous), proportions bloquees
    const int defaultW = roundToInt ((float) defaultH * baseW / baseH);
    setResizable (true, true);
    setResizeLimits (defaultW, defaultH, roundToInt ((float) maxH * baseW / baseH), maxH);
    hostLock.setLimits (defaultW, defaultH, roundToInt ((float) maxH * baseW / baseH), maxH);
    if (auto* cons = getConstrainer())
        cons->setFixedAspectRatio ((double) baseW / (double) baseH);
    setOpaque (true);
    setSize (defaultW, defaultH);
    setScaledHeight (sizeHeight (NineHandsWindow::openIndex (JucePlugin_Name, proc.uiSizeIdx.load(), numSizes)));   // taille du projet, sinon taille par defaut
    rebuildCaches();
    startTimerHz (30);
}

PickleAudioProcessorEditor::~PickleAudioProcessorEditor()
{
    PopupMenu::dismissAllActiveMenus();
    stopTimer();
}

//==============================================================================
int PickleAudioProcessorEditor::sizeHeight (int idx)
{
    const int h[numSizes] = { (int) defaultH, roundToInt (refH * 0.75f), (int) refH };
    return h[jlimit (0, numSizes - 1, idx)];
}

void PickleAudioProcessorEditor::setScaledHeight (int h)
{
    h = jlimit ((int) defaultH, (int) maxH, h);
    setSize (roundToInt ((float) h * baseW / baseH), h);
    hostLock.enforce();
}

Rectangle<int> PickleAudioProcessorEditor::scaled (Rectangle<float> r) const
{
    const float s = (float) getHeight() / baseH;
    return r.transformedBy (AffineTransform::scale (s)).getSmallestIntegerContainer();
}

float PickleAudioProcessorEditor::physicalScale() const
{
    if (forcedScale > 0.0f) return forcedScale;
    // echelle reelle relevee dans paint() : getApproximateScaleFactorForComponent peut renvoyer 1 sous Windows a 125 / 150 %
    return jlimit (1.0f, 4.0f, jmax (paintScale, (float) Component::getApproximateScaleFactorForComponent (this)));
}

void PickleAudioProcessorEditor::showStatus() { statusUntil = Time::getMillisecondCounterHiRes() + 2500.0; }

//==============================================================================
// Caches d'affichage (reconstruits par le timer seulement)
//==============================================================================
void PickleAudioProcessorEditor::rebuildCaches (float sc)
{
    if (sc <= 0.0f) sc = cacheScale > 0.0f ? cacheScale : physicalScale();
    const int w = getWidth(), h = getHeight();
    if (w <= 0 || h <= 0) return;
    if (w == cacheW && h == cacheH && std::abs (sc - cacheScale) < 0.01f && bgScaled.isValid()) return;
    cacheW = w; cacheH = h; cacheScale = sc;
    const int pw = roundToInt ((float) w * sc), ph = roundToInt ((float) h * sc);
    bgScaled = nh::fitImage (background, pw, ph);              // jamais d'agrandissement
    const float s = (float) h / baseH;
    auto fit = [s, sc] (const Image& src, Rectangle<float> r)        // jamais d'agrandissement des calques importes
    {
        return nh::fitImage (src, roundToInt (r.getWidth() * s * sc), roundToInt (r.getHeight() * s * sc));
    };
    ledGlowS    = fit (ledGlow, layout::glowRect);
    octGlowS    = fit (octGlow, layout::octGlowRect);
    pickleGlowS = fit (pickleGlow, layout::pickleGlowRect);
    octaveSwitch.rebuild (sc);
    voiceSwitch.rebuild (sc);
    repaint();
}

void PickleAudioProcessorEditor::resized()
{
    // anti-gel : jamais de setSize ici ; les limites du constrainer suffisent
    for (int i = 0; i < PickleAudioProcessor::numRamped; ++i)
    {
        const auto c = layout::knobPos[i]; const float d = layout::knobDraw[i] * 0.5f;   // carre de dessin (800 px -> 792 visibles)
        const Rectangle<float> r (c.x - d, c.y - d, d * 2.0f, d * 2.0f);
        const auto b = scaled (r);
        knobs[i]->setBounds (b);
        knobs[i]->setDrawRect (r.transformedBy (AffineTransform::scale ((float) getHeight() / baseH)) - b.getPosition().toFloat());
    }
    {
        // les images d'un inverseur sont toujours dessinees dans le meme rectangle : aucun saut a la bascule
        const auto s = AffineTransform::scale ((float) getHeight() / baseH);
        octaveSwitch.setWindow (layout::octSwitchWin.transformedBy (s));
        voiceSwitch .setWindow (layout::voiceSwitchWin.transformedBy (s));
    }
    footswitch.setBounds (scaled (layout::fsRect));
    resizeSettle = 4;
}

//==============================================================================
// Anti-gel v2 (NINE HANDS | DSP)
//==============================================================================
void PickleAudioProcessorEditor::useSoftwareRenderer()
{
    auto* peer = getPeer();
    if (peer != lastPeer) { lastPeer = peer; repaint(); }
   #if JUCE_WINDOWS
    if (peer != nullptr)
    {
        int sw = peer->getAvailableRenderingEngines().indexOf ("Software Renderer");
        if (sw < 0) sw = 0;
        if (peer->getCurrentRenderingEngine() != sw) peer->setCurrentRenderingEngine (sw);
    }
   #endif
}

void PickleAudioProcessorEditor::parentHierarchyChanged() { useSoftwareRenderer(); hostLock.track (*this); }
void PickleAudioProcessorEditor::visibilityChanged()      { useSoftwareRenderer(); if (isShowing()) repaint(); }

void PickleAudioProcessorEditor::askRepaint (Rectangle<int> r)
{
    if (repaintAskedMs <= 0.0) repaintAskedMs = Time::getMillisecondCounterHiRes();
    repaint (r);
}

//==============================================================================
String PickleAudioProcessorEditor::buildStatusLine() const
{
    const int i = lastChanged;
    if (i < 0) return {};
    const String id = valueIds[i];
    const float v = proc.raw (valueIds[i]);
    // noms affiches : majuscule a chaque mot (regle du 25 dec. 2026)
    if (i < PickleAudioProcessor::numRamped)
        return String (PickleAudioProcessor::learnDef (i).name) + "  " + String (roundToInt (v * 10.0f)) + " %";
    if (id == "octave") return "Octave  " + PickleAudioProcessor::octaveNames()[jlimit (0, 2, roundToInt (v))];
    if (id == "voice")  return "Voice  "  + PickleAudioProcessor::voiceNames()[v > 0.5f ? 1 : 0];
    if (id == "gate")   return "Noise Gate  " + PickleAudioProcessor::gateNames()[jlimit (0, 3, roundToInt (v))];
    return v > 0.5f ? "Effect On" : "Bypass";
}

String PickleAudioProcessorEditor::buildPresetLine() const
{
    const int cp = proc.currentPreset.load();
    String s;
    if (cp >= 0 && cp < PickleAudioProcessor::getNumFactoryPresets())
        s << "P" << (cp + 1) << "  " << PickleAudioProcessor::getFactoryPreset (cp).name;
    else if (cp > 100) s << "User " << (cp - 100);
    else               s << "Edited";
    if (proc.rawAt (PickleAudioProcessor::rActive) < 0.5f) s << "  (Bypass)";
    return s;
}

//==============================================================================
void PickleAudioProcessorEditor::timerCallback()
{
    const double now = Time::getMillisecondCounterHiRes();
    if (getPeer() != lastPeer || now - lastRendererCheckMs > 1000.0) { lastRendererCheckMs = now; useSoftwareRenderer(); }
    if (now - lastGlowReadMs > 3000.0)       // clic droit > Glow intensity : commun a toutes les fenetres (jamais dans paint)
    {
        lastGlowReadMs = now;
        const int pc = NineHandsGlow::percent (JucePlugin_Name);
        if (pc != glowPc) setGlowPercent (pc);
    }
    hostLock.track (*this);

    if (resizeSettle > 0 && --resizeSettle == 0) rebuildCaches();
    else if (resizeSettle == 0 && now - lastScaleCheckMs > 250.0)
    {
        lastScaleCheckMs = now;
        const float sc = physicalScale();
        if (std::abs (sc - cacheScale) > 0.01f) rebuildCaches (sc);
    }

    if (repaintAskedMs > 0.0 && isShowing() && now - repaintAskedMs > 1500.0 && lastPaintMs < repaintAskedMs)
    {
        repaintAskedMs = 0.0; lastPeer = nullptr;
        useSoftwareRenderer(); repaint();
    }

    octaveSwitch.tick (now);
    voiceSwitch.tick (now);

    int changed = -1, numChanged = 0;
    for (int i = 0; i < numValueIds; ++i)
    {
        const float v = proc.raw (valueIds[i]);
        if (std::abs (v - lastValues[i]) > 1.0e-4f) { lastValues[i] = v; changed = i; ++numChanged; }
    }
    const int pcount = proc.presetCounter.load();
    if (pcount != lastPresetCounter) { lastPresetCounter = pcount; numChanged = 0; }
    if (numChanged == 1) { lastChanged = changed; showStatus(); learnLineUntil = 0.0; }
    for (int i = 0; i < PickleAudioProcessor::numRamped; ++i)
        if (knobs[i]->isDragging()) { lastChanged = i; showStatus(); learnLineUntil = 0.0; }

    const int lt = proc.learnTarget.load();
    const int learned = proc.lastLearned.exchange (-1);
    if (learned >= 0)
    {
        learnLine = String (PickleAudioProcessor::learnDef (learned).name) + " = CC " + String (proc.ccMap[learned].load());
        learnLineUntil = now + 2000.0;
        statusUntil = jmax (statusUntil, learnLineUntil);
    }
    else if (lt >= 0)
    {
        learnLine = "MIDI Learn: move a control for " + String (PickleAudioProcessor::learnDef (lt).name);
        learnLineUntil = now + 200.0;
        statusUntil = jmax (statusUntil, now + 200.0);
    }
    const int mc = proc.midiCounter.load();
    if (mc != lastMidiCount) { lastMidiCount = mc; midiFlash = 8; }
    if (midiFlash > 0) --midiFlash;

    // anti-scintillement (regle du 6 dec. 2026) : jamais les deux textes en meme temps, pas de fondu croise.
    // La ligne d'etat remplace le nom du preset tout de suite et le nom revient ~2,5 s apres le dernier reglage.
    statusAlpha = now < statusUntil ? 1.0f : 0.0f;

    // LED verte + PICKLE vert = effet actif ; LED d'octave = octave en service (Fat ou Bright) et effet actif
    const bool on = proc.rawAt (PickleAudioProcessor::rActive) > 0.5f;
    ledLevel += ((on ? 1.0f : 0.0f) - ledLevel) * (on ? 0.45f : 0.28f);
    if (ledLevel < 0.003f) ledLevel = 0.0f;
    if (ledLevel > 0.997f) ledLevel = 1.0f;
    if (std::abs (ledLevel - drawnLed) > 0.004f)
    {
        drawnLed = ledLevel;
        askRepaint (scaled (layout::glowRect));
        askRepaint (scaled (layout::pickleGlowRect));
    }
    const bool octOn = on && roundToInt (proc.rawAt (PickleAudioProcessor::rOctave)) != 0;
    octLedLevel += ((octOn ? 1.0f : 0.0f) - octLedLevel) * (octOn ? 0.45f : 0.28f);
    if (octLedLevel < 0.003f) octLedLevel = 0.0f;
    if (octLedLevel > 0.997f) octLedLevel = 1.0f;
    if (std::abs (octLedLevel - drawnOctLed) > 0.004f)
    {
        drawnOctLed = octLedLevel;
        askRepaint (scaled (layout::octGlowRect));
    }

    const auto l1 = (learnLineUntil > 0.0 && now < learnLineUntil + 800.0 ? learnLine : buildStatusLine()), pl = buildPresetLine();
    const bool textChanged = l1 != lastLine1;
    lastLine1 = l1;
    if (std::abs (statusAlpha - drawnStatus) > 0.003f || (statusAlpha > 0.0f && textChanged))
    {
        drawnStatus = statusAlpha;
        askRepaint (scaled (barRect.expanded (3.0f)));
    }
    if (pl != lastPreset || hoverZone != drawnHover || midiFlash > 0)
    {
        lastPreset = pl; drawnHover = hoverZone;
        askRepaint (scaled (barRect.expanded (3.0f)));
    }
}

//==============================================================================
// Lumieres : surcalques « lentille allumee + halo » des LED et PICKLE vert, en fondu.
// Glow intensity (clic droit) dose le halo ; la lentille allumee reste pleine.
//==============================================================================
void PickleAudioProcessorEditor::drawGlows (Graphics& g)
{
    auto layer = [&] (float level, const Image& img, Rectangle<float> r, Point<float> lens)
    {
        if (level <= 0.003f || ! img.isValid()) return;
        const float gl = glowAmt();
        g.setOpacity (level * gl); g.drawImage (img, r);
        if (gl < 0.999f && lens.x > 0.0f)
        {
            Graphics::ScopedSaveState ss (g);
            const float lr = layout::ledVisibleR;
            g.reduceClipRegion (Rectangle<float> (lens.x - lr, lens.y - lr, lr * 2.0f, lr * 2.0f).getSmallestIntegerContainer());
            g.setOpacity (level * (1.0f - gl)); g.drawImage (img, r);
        }
        g.setOpacity (1.0f);
    };
    layer (ledLevel,    ledGlowS.isValid()    ? ledGlowS    : ledGlow,    layout::glowRect,       layout::ledPos);
    layer (octLedLevel, octGlowS.isValid()    ? octGlowS    : octGlow,    layout::octGlowRect,    layout::octLedPos);
    layer (ledLevel,    pickleGlowS.isValid() ? pickleGlowS : pickleGlow, layout::pickleGlowRect, { -1.0f, -1.0f });
}

void PickleAudioProcessorEditor::drawStatus (Graphics& g)
{
    // ecran unique : la ligne d'etat remplace la barre de presets, sans fondu croise
    // la decoupe noire de l'ecran est cuite dans le fond : seul le texte est dessine
    const auto r = barRect;
    const float a = statusAlpha;
    if (a <= 0.0f) return;
    g.setFont (Font (FontOptions (labelFace).withHeight (barFont)));
    g.setColour (screenInk.withAlpha (a));
    g.drawFittedText (lastLine1, r.reduced (r.getHeight() * 0.5f, 0.0f).toNearestInt(), Justification::centred, 1, 0.6f);
}

void PickleAudioProcessorEditor::drawPresetBar (Graphics& g)
{
    const float a = 1.0f - statusAlpha;                 // la barre de presets revient quand la ligne d'etat s'efface
    if (a <= 0.0f) return;
    const auto r = barRect;
    const float aw = 30.0f;
    auto arrow = [&] (Rectangle<float> ar, bool left, bool hot)
    {
        Path p; const auto c = ar.getCentre(); const float sz = 5.5f;
        if (left) p.addTriangle (c.x + sz * 0.6f, c.y - sz, c.x + sz * 0.6f, c.y + sz, c.x - sz * 0.8f, c.y);
        else      p.addTriangle (c.x - sz * 0.6f, c.y - sz, c.x - sz * 0.6f, c.y + sz, c.x + sz * 0.8f, c.y);
        g.setColour (screenInk.withAlpha ((hot ? 1.0f : 0.6f) * a));
        g.fillPath (p);
    };
    arrow (r.withWidth (aw), true, hoverZone == 1);
    arrow (r.withTrimmedLeft (r.getWidth() - aw), false, hoverZone == 3);
    g.setFont (Font (FontOptions (labelFace).withHeight (barFont)));
    g.setColour ((midiFlash > 0 ? Colour (0xffc8ff9c) : screenInk).withAlpha ((hoverZone == 2 ? 1.0f : 0.92f) * a));
    g.drawFittedText (lastPreset, r.reduced (aw, 0.0f).toNearestInt(), Justification::centred, 1, 0.7f);
}

void PickleAudioProcessorEditor::paint (Graphics& g)
{
    lastPaintMs = Time::getMillisecondCounterHiRes();
    repaintAskedMs = 0.0;
    paintScale = g.getInternalContext().getPhysicalPixelScaleFactor();      // simple lecture : le timer reconstruit les caches si elle change
    g.fillAll (Colour (0xff111112));          // autour des jacks : le fond de l'image est transparent
    const Image& bg = bgScaled.isValid() ? bgScaled : background;
    g.setImageResamplingQuality (&bg == &background ? Graphics::highResamplingQuality : Graphics::lowResamplingQuality);
    if (bg.isValid()) g.drawImage (bg, getLocalBounds().toFloat());

    const float s = (float) getHeight() / baseH;
    g.addTransform (AffineTransform::scale (s));
    g.setImageResamplingQuality (Graphics::mediumResamplingQuality);
    drawGlows (g);
    drawStatus (g);
    drawPresetBar (g);
}

//==============================================================================
// Souris : barre de presets (fleches = precedent / suivant, nom = menu deroulant), clic droit = menu
//==============================================================================
static int presetZoneAt (Point<float> p)
{
    if (! presetRect.contains (p)) return 0;
    if (p.x < presetRect.getX() + 30.0f) return 1;
    if (p.x > presetRect.getRight() - 30.0f) return 3;
    return 2;
}

void PickleAudioProcessorEditor::mouseMove (const MouseEvent& e)
{
    const float s = (float) getHeight() / baseH;
    hoverZone = presetZoneAt (e.position / s);
    setMouseCursor (hoverZone != 0 ? MouseCursor::PointingHandCursor : MouseCursor::NormalCursor);
}

void PickleAudioProcessorEditor::mouseExit (const MouseEvent&) { hoverZone = 0; }

void PickleAudioProcessorEditor::mouseDown (const MouseEvent& e)
{
    if (e.mods.isPopupMenu()) { showContextMenu(); return; }
    const float s = (float) getHeight() / baseH;
    if (statusAlpha > 0.0f && barRect.contains (e.position / s))
    {   // la ligne d'etat ne bloque pas : un clic fait revenir la barre de presets
        statusUntil = 0.0; learnLineUntil = 0.0;
        return;
    }
    switch (presetZoneAt (e.position / s))
    {
        case 1: stepPreset (-1); break;
        case 2: showPresetMenu(); break;
        case 3: stepPreset (1); break;
        default: break;
    }
}

void PickleAudioProcessorEditor::stepPreset (int delta)
{
    const int n = PickleAudioProcessor::getNumFactoryPresets();
    int cp = proc.currentPreset.load();
    if (cp < 0 || cp >= n) cp = delta > 0 ? -1 : 0;
    proc.applyFactoryPreset ((cp + delta + n) % n);
}

void PickleAudioProcessorEditor::showPresetMenu()
{
    PopupMenu m;
    m.setLookAndFeel (&menuLnf);
    NineHandsMenu::addHeader (m, menuLnf.f, NineHandsMenu::icoPreset, menuAccent, "Presets", buildPresetLine());
    m.addSectionHeader ("Factory presets");
    for (int i = 0; i < PickleAudioProcessor::getNumFactoryPresets(); ++i)
        m.addItem (100 + i, String (i + 1) + ". " + PickleAudioProcessor::getFactoryPreset (i).name, true, proc.currentPreset.load() == i);
    m.addSeparator();
    PopupMenu load, save;
    for (int slot = 1; slot <= 9; ++slot)
    {
        const bool exists = proc.hasUserPreset (slot);
        load.addItem (200 + slot, "User " + String (slot) + (exists ? "" : "  (empty)"), exists, proc.currentPreset.load() == 100 + slot);
        save.addItem (300 + slot, "User " + String (slot) + (exists ? "  (overwrite)" : ""));
    }
    m.addSubMenu ("Load user preset", load);
    m.addSubMenu ("Save user preset", save);

    m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (scaled (presetRect))),
        [safe = Component::SafePointer<PickleAudioProcessorEditor> (this)] (int r)
        {
            if (safe == nullptr || r == 0) return;
            auto& pr = safe->proc;
            if      (r >= 100 && r < 200) pr.applyFactoryPreset (r - 100);
            else if (r > 200 && r < 300)  pr.loadUserPreset (r - 200);
            else if (r > 300 && r < 400)  pr.saveUserPreset (r - 300);
            safe->showStatus();
        });
}

void PickleAudioProcessorEditor::handleMidiMenu (int r)
{
    if (r >= 1000 && r < 1000 + PickleAudioProcessor::numLearn)      proc.learnTarget.store (r - 1000);
    else if (r >= 1100 && r < 1100 + PickleAudioProcessor::numLearn) proc.ccMap[r - 1100].store (-1);
    else if (r == 1200) proc.learnTarget.store (-1);
    else if (r == 1201) { proc.learnTarget.store (-1); proc.resetMidiMap(); }
}

void PickleAudioProcessorEditor::setGlowPercent (int pc)
{
    glowPc = NineHandsGlow::sanitize (pc);
    drawnLed = drawnOctLed = -1.0f;         // le timer redessine les lumieres
}

PopupMenu PickleAudioProcessorEditor::buildContextMenu (int learnIdx)
{
    using namespace NineHandsMenu;
    PopupMenu menu;
    menu.setLookAndFeel (&menuLnf);
    auto ccText = [this] (int i)
    {
        const int cc = proc.ccMap[i].load();
        return cc >= 0 ? "CC " + String (cc) : String ("not assigned");
    };
    const int lt = proc.learnTarget.load();
    if (learnIdx >= 0)
    {
        // menu d'une commande (tronc commun) : en-tete, MIDI Learn, Clear MIDI, Cancel MIDI learn
        const int i = learnIdx;
        const String name = PickleAudioProcessor::learnDef (i).name;
        const int ico = learnIdx < PickleAudioProcessor::numRamped ? icoKnob : (learnIdx == PickleAudioProcessor::lFoot ? icoPedal : icoSwitch);
        addHeader (menu, menuLnf.f, ico, menuAccent, name, "MIDI: " + ccText (learnIdx));
        menu.addItem (1000 + learnIdx, "MIDI Learn: " + name, true, lt == learnIdx);
        menu.addItem (1100 + learnIdx, "Clear MIDI: " + name, proc.ccMap[learnIdx].load() >= 0);
        menu.addItem (1200, "Cancel MIDI learn", lt >= 0);
        return menu;
    }

    // menu de la pedale (tronc commun) : presets, reglages propres, MIDI, Plugin size, Glow intensity
    addHeader (menu, menuLnf.f, icoPedal, menuAccent, "Strong Pickle", "Jumbo fuzz  v" + String (JucePlugin_VersionString));
    PopupMenu factory;
    for (int i = 0; i < PickleAudioProcessor::getNumFactoryPresets(); ++i)
        NineHandsMenu::addItem (factory, 100 + i, String (i + 1) + ". " + PickleAudioProcessor::getFactoryPreset (i).name, NineHandsMenu::icoDot, true, proc.currentPreset.load() == i);
    menu.addSubMenu ("Factory presets", factory);
    PopupMenu load, save;
    for (int slot = 1; slot <= 9; ++slot)
    {{
        const bool exists = proc.hasUserPreset (slot);
        load.addItem (200 + slot, "User " + String (slot) + (exists ? "" : "  (empty)"), exists, proc.currentPreset.load() == 100 + slot);
        save.addItem (300 + slot, "User " + String (slot) + (exists ? "  (overwrite)" : ""));
    }}
    menu.addSubMenu ("Load user preset", load);
    menu.addSubMenu ("Save user preset", save);
    menu.addSeparator();
    PopupMenu settings;
    const int gNow = jlimit (0, 3, roundToInt (proc.rawAt (PickleAudioProcessor::rGate)));
    const char* gateNames[4] = { "Off", "Light (default)", "Medium", "Strong" };
    settings.addSectionHeader ("Noise Gate");
    for (int i = 0; i < 4; ++i) NineHandsMenu::addItem (settings, 50 + i, gateNames[i], i == 0 ? NineHandsMenu::icoDot : NineHandsMenu::icoGate, true, gNow == i);
    menu.addSubMenu ("Settings", settings);
    menu.addSeparator();

    PopupMenu midi;
    midi.addSectionHeader ("MIDI Learn");
    for (int i : { 0, 1, 2, 4, 5, 3, (int) PickleAudioProcessor::lVoice, (int) PickleAudioProcessor::lOctave, (int) PickleAudioProcessor::lFoot })   // ordre de la facade
        NineHandsMenu::addItem (midi, 1000 + i, "Learn: " + String (PickleAudioProcessor::learnDef (i).name) + " (" + ccText (i) + ")", (i == PickleAudioProcessor::lFoot) ? NineHandsMenu::icoSwitch : NineHandsMenu::icoMidi, true, lt == i);
    midi.addSeparator();
    midi.addItem (1200, "Cancel MIDI learn", lt >= 0);
    midi.addItem (1201, "Clear all MIDI assignments");
    menu.addSubMenu ("MIDI", midi);
    menu.addSeparator();

    const char* names[numSizes] = { "60 %", "75 %", "100 %" };
    const int heights[numSizes] = { sizeHeight (0), sizeHeight (1), sizeHeight (2) };
    menu.addSubMenu ("Plugin size", NineHandsWindow::sizeMenu (JucePlugin_Name, numSizes, names, heights, getHeight()));
    menu.addSubMenu ("Glow intensity", NineHandsWindow::glowMenu (glowPc));
    return menu;
}

void PickleAudioProcessorEditor::showContextMenu (int learnIdx)
{
    auto menu = buildContextMenu (learnIdx);
    menu.showMenuAsync (PopupMenu::Options().withMousePosition(),       // menu clic droit : toujours la ou l'on clique
        [safe = Component::SafePointer<PickleAudioProcessorEditor> (this)] (int r)
        {
            if (safe == nullptr || r == 0) return;
            auto& ed = *safe;
            auto& pr = ed.proc;
            int inst = pr.uiSizeIdx.load();
            const int sz = NineHandsWindow::handleSize (r, JucePlugin_Name, numSizes, inst);
            if (sz >= 0) { pr.uiSizeIdx = inst; ed.setScaledHeight (ed.sizeHeight (sz)); return; }
            if (const int pc = NineHandsWindow::handleGlow (r, JucePlugin_Name))
            {
                ed.setGlowPercent (pc);
                ed.learnLine = "Glow  " + String (pc) + " %";        // ligne d'etat, brievement
                ed.learnLineUntil = Time::getMillisecondCounterHiRes() + 1500.0;
                ed.statusUntil = jmax (ed.statusUntil, ed.learnLineUntil);
                return;
            }
            if (false) {}
            else if (r == NineHandsWindow::idLatch)     pr.setParamValue ("midiFsMode", 0.0f);
            else if (r == NineHandsWindow::idMomentary) pr.setParamValue ("midiFsMode", 1.0f);
            else if (r >= 50 && r <= 53) pr.setParamValue ("gate", (float) (r - 50));
            else if (r >= 100 && r < 200) pr.applyFactoryPreset (r - 100);
            else if (r > 200 && r < 300)  pr.loadUserPreset (r - 200);
            else if (r > 300 && r < 400)  pr.saveUserPreset (r - 300);
            else if (r >= 1000) { ed.handleMidiMenu (r); return; }
            ed.showStatus();
        });
}
