#include "PluginProcessor.h"
#include "NineHandsFolder.h"
#include "PluginEditor.h"

using namespace juce;

//==============================================================================
// Presets d'usine - reglages notes comme sur la pedale (0 a 10, 5 = midi)
//==============================================================================
static const PicklePreset factoryPresets[] =
{
    // v2.1 : moteur. CRUNCH vers la droite = plus compresse (sens de la pedale).
    //  nom                      loud  sust  filt  crunch scoop  octave
    { "Classic Pickle",          5.0f, 5.0f, 5.0f, 5.0f,  5.0f },   // tous les potards a midi
    { "Siamese Dream",           5.0f, 7.0f, 5.5f, 10.f,  5.0f },   // sustain vers 14 h, filter a midi, mediums a peine creuses, compresse
    { "Smooth Low Fuzz",         6.5f, 2.5f, 5.0f, 8.0f,  5.0f },   // sustain vers 9 h : fuzz lisse
    { "Sputter Zone",            5.5f, 4.0f, 5.5f, 2.0f,  5.0f },   // sustain sous midi, crunch bas : les fins de notes se cassent
    { "Open Crunch",             5.0f, 4.0f, 6.0f, 0.0f,  5.0f },
    { "Scooped Power Chords",    5.0f, 7.0f, 6.0f, 8.0f,  7.0f },
    { "Dark Wool",               6.0f, 6.0f, 2.0f, 8.0f,  5.0f },
    { "Bright Lead",             5.5f, 8.5f, 7.5f, 5.0f,  4.0f },
    { "Amp Pusher",              9.5f, 1.5f, 6.5f, 5.0f,  5.0f },   // peu de fuzz, beaucoup de volume devant un ampli deja sature
    { "Bass Pickle",             5.0f, 4.0f, 3.5f, 8.0f,  6.0f },
    { "Doom Sludge",             6.0f, 10.f, 4.5f, 10.f,  7.0f },
    { "7 Words",                 5.0f, 6.0f, 6.0f, 5.0f,  4.5f },   // riff hache, epais et net, mediums presents
    { "Octave Lead",             5.0f, 7.5f, 6.5f, 10.f,  5.0f, 1 },// OCTAVE Fat : octave au-dessus, micro manche apres la 12e case
};

int PickleAudioProcessor::getNumFactoryPresets() { return (int) std::size (factoryPresets); }

const PicklePreset& PickleAudioProcessor::getFactoryPreset (int i)
{
    return factoryPresets[(size_t) jlimit (0, getNumFactoryPresets() - 1, i)];
}

const char* PickleAudioProcessor::rampedId (int i)
{
    static const char* ids[numRamped] = { "loudness", "sustain", "filter", "crunch", "scoop", "clip" };
    return ids[jlimit (0, numRamped - 1, i)];
}

const char* PickleAudioProcessor::knobId (int i)
{
    static const char* ids[numKnobs] = { "loudness", "sustain", "filter" };
    return ids[jlimit (0, numKnobs - 1, i)];
}

const PickleAudioProcessor::LearnDef& PickleAudioProcessor::learnDef (int i)
{
    static const LearnDef defs[numLearn] =
    {
        { "loudness", "Loudness",   ccLoudness, learnContinuous },
        { "sustain",  "Sustain",    ccSustain,  learnContinuous },
        { "filter",   "Filter",     ccFilter,   learnContinuous },
        { "crunch",   "Crunch",     ccCrunch,   learnContinuous },  // v1.6 : petit potard
        { "scoop",    "Scoop",      ccScoop,    learnContinuous },  // v1.6 : petit potard
        { "clip",     "Clip",       -1,         learnContinuous },  // v2.2 : petit potard
        { "active",   "Bypass",     ccBypassFs, learnFootswitch },
        { "octave",   "Octave",     ccOctave,   learnToggle },      // 0-42 Off, 43-84 Fat, 85-127 Bright
        { "voice",    "Voice",      -1,         learnToggle },      // v2.2 : 0-63 = 1, 64-127 = 2
    };
    return defs[jlimit (0, numLearn - 1, i)];
}

void PickleAudioProcessor::resetMidiMap()
{
    for (int i = 0; i < numLearn; ++i) ccMap[i].store (-1);     // v1.3.1 : aucune assignation par defaut, tout passe par le MIDI Learn
}

//==============================================================================
PickleAudioProcessor::PickleAudioProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  AudioChannelSet::stereo(), true)
                        .withOutput ("Output", AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STRONGPICKLE", createLayout())
{
    setLatencySamples (pickle::Engine::latencyInt());
    for (int i = 0; i < numRaw; ++i) rawPtr[i] = apvts.getRawParameterValue (rawIds[i]);
    for (int i = 0; i < numQueued; ++i) { pendingValue[i] = 0.0f; pendingSet[i] = false; }
    resetMidiMap();
    startTimerHz (60);
}

AudioProcessorValueTreeState::ParameterLayout PickleAudioProcessor::createLayout()
{
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    const auto& d = factoryPresets[0];

    auto knob = [] (const String& id, const String& name, float def)
    {
        return std::make_unique<AudioParameterFloat> (
            ParameterID { id, 1 }, name, NormalisableRange<float> (0.0f, 10.0f, 0.01f), def,
            AudioParameterFloatAttributes().withStringFromValueFunction (
                [] (float v, int) { return String (roundToInt (v * 10.0f)) + " %"; }));
    };

    p.push_back (knob ("loudness", "Loudness", d.loudness));
    p.push_back (knob ("sustain",  "Sustain",  d.sustain));
    p.push_back (knob ("filter",   "Filter",   d.filter));
    p.push_back (knob ("crunch",   "Crunch",   d.crunch));     // v1.6 : petits potards (avant : inverseurs)
    p.push_back (knob ("scoop",    "Scoop",    d.scoop));
    p.push_back (std::make_unique<AudioParameterBool> (ParameterID { "active", 1 }, "Footswitch", true));
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { "midiFsMode", 1 }, "MIDI Footswitch Mode",
                                                         StringArray { "Latching (127 / 0)", "Momentary (toggle)" }, 0));
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { "gate", 1 }, "Noise Gate", gateNames(), 1));
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { "octave", 1 }, "Octave", octaveNames(), d.octave));
    // ajoutes en v2.0 a la fin : l'ordre des anciens parametres ne change pas. v2.2 : VOICE = inverseur 1 / 2 (memes identifiants,
    // memes positions 0 et 1 pour l'automation), CLIP = potard de la facade
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { "voice", 2 }, "Voice", voiceNames(), 0));
    p.push_back (std::make_unique<AudioParameterFloat> (
        ParameterID { "clip", 2 }, "Clip", NormalisableRange<float> (0.0f, 10.0f, 0.01f), 10.0f,
        AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return String (roundToInt (v * 10.0f)) + " %"; })));
    return { p.begin(), p.end() };
}

bool PickleAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto in = layouts.getMainInputChannelSet(), out = layouts.getMainOutputChannelSet();
    if (out != AudioChannelSet::mono() && out != AudioChannelSet::stereo()) return false;
    return in == out;
}

void PickleAudioProcessor::setParamValue (const String& id, float plain)
{
    if (auto* prm = apvts.getParameter (id))
    {
        prm->beginChangeGesture();
        prm->setValueNotifyingHost (prm->convertTo0to1 (plain));
        prm->endChangeGesture();
    }
}

// Anti-gel : jamais d'appel a l'hote (setValueNotifyingHost) ni d'allocation depuis le thread audio.
void PickleAudioProcessor::setParamFromAudio (int qi, float plain)
{
    if (qi < 0 || qi >= numQueued) return;
    pendingValue[qi].store (plain, std::memory_order_relaxed);
    pendingSet[qi].store (true, std::memory_order_release);
}

void PickleAudioProcessor::timerCallback()
{
    for (int i = 0; i < numQueued; ++i)
        if (pendingSet[i].exchange (false, std::memory_order_acquire))
            if (auto* prm = apvts.getParameter (learnDef (i).id))
                prm->setValueNotifyingHost (prm->convertTo0to1 (pendingValue[i].load (std::memory_order_relaxed)));
}

//==============================================================================
void PickleAudioProcessor::prepareToPlay (double sampleRate, int)
{
    sr = sampleRate;
    engine.prepare (sr, jmax (1, getTotalNumOutputChannels()));
    for (auto& r : ramps) { r.active = false; r.left = 0; }
    setLatencySamples (pickle::Engine::latencyInt());
}

//==============================================================================
// MIDI
//==============================================================================
float PickleAudioProcessor::mapCC (int k, float raw01)
{
    auto& r = ramps[k];
    if (raw01 < r.lo) r.lo = raw01;
    if (raw01 > r.hi) r.hi = raw01;
    float v = raw01;
    if (r.hi - r.lo > 0.4f) v = (raw01 - r.lo) / (r.hi - r.lo);
    constexpr float dz = 0.02f;
    return jlimit (0.0f, 1.0f, (v - dz) / (1.0f - 2.0f * dz));
}

void PickleAudioProcessor::handleMidi (MidiBuffer& midi)
{
    const bool latching = true;                     // footswitchs MIDI : 127 = on / 0 = off (menu final)

    for (const auto meta : midi)
    {
        const auto m = meta.getMessage();
        const juce::int64 when = sampleClock + meta.samplePosition;

        if (m.isController())
        {
            const int cc = m.getControllerNumber(), v = m.getControllerValue();
            bool known = true;

            auto knobFromCC = [&] (int k, float raw01)
            {
                auto& r = ramps[k];
                const float target = mapCC (k, raw01) * 10.0f;
                if (! r.active) r.value = rawAt (k);
                const double interval = (double) (when - r.lastTime);
                r.left = (int) jlimit (0.002 * sr, 0.040 * sr, interval);
                r.lastTime = when;
                r.target = target;
                r.step = (r.target - r.value) / (float) r.left;
                r.active = true;
                setParamFromAudio (k, target);
                currentPreset = -1;
            };

            // MIDI Learn : le premier CC recu est affecte a la commande visee (il n'agit pas sur le son)
            const int lt = learnTarget.load();
            if (lt >= 0 && lt < numLearn && cc < 120)
            {
                for (int j = 0; j < numLearn; ++j)
                    if (j != lt && ccMap[j].load() == cc) ccMap[j].store (-1);
                ccMap[lt].store (cc);
                if (lt < numRamped) ramps[lt].msb = -1;
                if (learnDef (lt).type == learnFootswitch) prevFsCC[lt] = v;
                lastLearned.store (lt);
                learnTarget.store (-1);
                lastMidiCC = cc; lastMidiValue = v; ++midiCounter;
                continue;
            }

            int ctl = -1;
            for (int j = 0; j < numLearn; ++j)
                if (ccMap[j].load (std::memory_order_relaxed) == cc) { ctl = j; break; }
            int lsbOf = -1;
            if (ctl < 0)
                for (int k = 0; k < numRamped; ++k)
                {
                    const int msbCC = ccMap[k].load (std::memory_order_relaxed);
                    if (msbCC >= 0 && msbCC < 32 && cc == msbCC + 32) { lsbOf = k; break; }
                }

            if (ctl >= 0 && ctl < numRamped)
            {
                ramps[ctl].msb = v;
                knobFromCC (ctl, (float) v / 127.0f);
            }
            else if (lsbOf >= 0)
            {
                if (ramps[lsbOf].msb >= 0)
                    knobFromCC (lsbOf, (float) (ramps[lsbOf].msb * 128 + v) / 16383.0f);   // CC 14 bits
            }
            else if (ctl == lVoice)
            {
                setParamFromAudio (ctl, v < 64 ? 0.0f : 1.0f);                      // 0-63 = 1, 64-127 = 2
                currentPreset = -1;
            }
            else if (ctl == lOctave)
            {
                setParamFromAudio (ctl, v < 43 ? 0.0f : (v < 85 ? 1.0f : 2.0f));   // 0-42 Off, 43-84 Fat, 85-127 Bright
                currentPreset = -1;
            }
            else if (ctl == lFoot)
            {
                int& prev = prevFsCC[ctl];
                const float cur = pendingSet[ctl].load() ? pendingValue[ctl].load() : rawAt (rActive);
                if (latching)                   setParamFromAudio (ctl, v >= 64 ? 1.0f : 0.0f);
                else if (v >= 64 && prev < 64)  setParamFromAudio (ctl, cur > 0.5f ? 0.0f : 1.0f);
                prev = v;
            }
            else known = false;

            if (known) { lastMidiCC = cc; lastMidiValue = v; ++midiCounter; }
        }
    }
    midi.clear();
}

void PickleAudioProcessor::handleAsyncUpdate()
{
    const int p = pendingPreset.exchange (-1);
    if (p >= 0) applyFactoryPreset (p);
}

//==============================================================================
void PickleAudioProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midi)
{
    ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    handleMidi (midi);
    if (n == 0) return;

    for (int c = getTotalNumInputChannels(); c < getTotalNumOutputChannels(); ++c)
        buffer.clear (c, 0, n);

    pickle::Params p;
    float* knobs[numRamped] = { &p.loudness, &p.sustain, &p.filter, &p.crunch, &p.scoop, &p.clip };
    for (int k = 0; k < numRamped; ++k)
    {
        auto& r = ramps[k];
        if (r.active)
        {
            const int adv = jmin (r.left, n);
            r.value += r.step * (float) adv;
            r.left -= adv;
            if (r.left <= 0) { r.value = r.target; r.active = false; }
            *knobs[k] = r.value;
        }
        else
            *knobs[k] = rawAt (k);
    }
    p.octave = jlimit (0, 2, roundToInt (rawAt (rOctave)));
    p.active = rawAt (rActive) > 0.5f;
    p.gate   = jlimit (0, 3, roundToInt (rawAt (rGate)));
    p.voice  = rawAt (rVoice) > 0.5f ? 10.0f : 0.0f;          // inverseur 1 / 2

    const int nCh = jmin (2, buffer.getNumChannels());
    float* io[2] = { buffer.getWritePointer (0), nCh > 1 ? buffer.getWritePointer (1) : nullptr };
    engine.process (io, n, p);
    sampleClock += n;
}

//==============================================================================
// Presets
//==============================================================================
int PickleAudioProcessor::getCurrentProgram()
{
    const int c = currentPreset.load();
    return (c >= 0 && c < getNumFactoryPresets()) ? c : 0;
}

void PickleAudioProcessor::applyFactoryPreset (int index)
{
    const auto& p = getFactoryPreset (index);
    setParamValue ("loudness", p.loudness); setParamValue ("sustain", p.sustain); setParamValue ("filter", p.filter);
    setParamValue ("crunch", p.crunch); setParamValue ("scoop", p.scoop);
    setParamValue ("octave", (float) p.octave);
    setParamValue ("voice", 0.0f); setParamValue ("clip", 10.0f);
    currentPreset = jlimit (0, getNumFactoryPresets() - 1, index);
    ++presetCounter;
}

File PickleAudioProcessor::getUserPresetFile()
{
    return File::getSpecialLocation (File::userApplicationDataDirectory)
             .getChildFile (nhd::folderName()).getChildFile ("Strong Pickle").getChildFile ("UserPresets.xml");
}

static const char* presetIds[] = { "loudness", "sustain", "filter", "crunch", "scoop", "octave", "voice", "clip" };

// v1.6 : anciens inverseurs CRUNCH / SCOOP (0 = bas, 1 = haut) -> position equivalente des petits potards
static float convertOldSwitch (const char* id, float v)
{
    if (std::strcmp (id, "crunch") == 0) return v >= 0.5f ? 5.0f : 0.0f;
    if (std::strcmp (id, "scoop") == 0)  return v >= 0.5f ? 10.0f : 5.0f;
    return v;
}

// v2.0 : CRUNCH vers la droite = compresse ; avant, c'etait l'inverse
static float convertCrunchV3 (float v) { return jlimit (0.0f, 10.0f, 10.0f - v); }

// v2.2 : VOICE = inverseur 1 / 2 (index 0 / 1) ; en v2.0 et v2.1, reglage 0..10 -> position la plus proche
static float convertVoiceV4 (float v) { return v >= 5.0f ? 1.0f : 0.0f; }

bool PickleAudioProcessor::saveUserPreset (int slot)
{
    if (slot < 1 || slot > 9) return false;
    auto file = getUserPresetFile();
    file.getParentDirectory().createDirectory();
    std::unique_ptr<XmlElement> root;
    if (file.existsAsFile()) root = XmlDocument::parse (file);
    if (root == nullptr || ! root->hasTagName ("UserPresets")) root = std::make_unique<XmlElement> ("UserPresets");
    for (auto* e = root->getFirstChildElement(); e != nullptr; e = e->getNextElement())
        if (e->getIntAttribute ("slot") == slot) { root->removeChildElement (e, true); break; }
    auto* e = root->createNewChildElement ("Preset");
    e->setAttribute ("slot", slot);
    e->setAttribute ("v", 4);                                  // v1.6 : crunch / scoop en potards 0..10 ; v2.0 : sens de crunch ; v2.2 : voice 1 / 2
    for (auto* id : presetIds) e->setAttribute (id, (double) raw (id));
    const bool ok = root->writeTo (file);
    if (ok) { currentPreset = 100 + slot; ++presetCounter; }
    return ok;
}

bool PickleAudioProcessor::loadUserPreset (int slot)
{
    const auto file = getUserPresetFile();
    if (! file.existsAsFile()) return false;
    auto root = XmlDocument::parse (file);
    if (root == nullptr) return false;
    for (auto* e = root->getFirstChildElement(); e != nullptr; e = e->getNextElement())
        if (e->getIntAttribute ("slot") == slot)
        {
            const bool oldSwitches = e->getIntAttribute ("v", 1) < 2;   // presets d'avant la v1.6 : inverseurs 0 / 1
            for (auto* id : presetIds)
                if (e->hasAttribute (id))
                {
                    float v = (float) e->getDoubleAttribute (id);
                    if (oldSwitches) v = convertOldSwitch (id, v);
                    if (e->getIntAttribute ("v", 1) < 3 && std::strcmp (id, "crunch") == 0) v = convertCrunchV3 (v);
                    if (e->getIntAttribute ("v", 1) < 4 && std::strcmp (id, "voice") == 0)  v = convertVoiceV4 (v);
                    setParamValue (id, v);
                }
                else if (std::strcmp (id, "octave") == 0) setParamValue (id, 0.0f);   // presets d'avant la v1.3 : sans octave
                else if (std::strcmp (id, "voice") == 0) setParamValue (id, 0.0f);    // presets d'avant la v2.0
                else if (std::strcmp (id, "clip") == 0)  setParamValue (id, 10.0f);
            currentPreset = 100 + slot; ++presetCounter;
            return true;
        }
    return false;
}

bool PickleAudioProcessor::hasUserPreset (int slot) const
{
    const auto file = getUserPresetFile();
    if (! file.existsAsFile()) return false;
    if (auto root = XmlDocument::parse (file))
        for (auto* e = root->getFirstChildElement(); e != nullptr; e = e->getNextElement())
            if (e->getIntAttribute ("slot") == slot) return true;
    return false;
}

//==============================================================================
void PickleAudioProcessor::getStateInformation (MemoryBlock& dest)
{
    auto state = apvts.copyState();
    state.setProperty ("currentPreset", currentPreset.load(), nullptr);
    state.setProperty ("uiSize", uiSizeIdx.load(), nullptr);
    for (int i = 0; i < numLearn; ++i)
        state.setProperty (String ("cc_") + learnDef (i).id, ccMap[i].load(), nullptr);
    state.setProperty ("midiMapVersion", 2, nullptr);
    state.setProperty ("knobsVersion", 4, nullptr);           // v1.6 : crunch / scoop en potards ; v2.0 : sens de crunch ; v2.2 : voice 1 / 2
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, dest);
}

void PickleAudioProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto state = ValueTree::fromXml (*xml);
            currentPreset = (int) state.getProperty ("currentPreset", 0);
            uiSizeIdx = jlimit (-1, 2, (int) state.getProperty ("uiSize", -1));
            // projets d'avant la v1.3.1 : si la table enregistree est exactement l'ancienne table d'usine (CC 20-26,
            // cc_octave absent avant la v1.3.0), elle n'a jamais ete modifiee -> videe ; sinon gardee telle quelle
            const bool midiV2 = (int) state.getProperty ("midiMapVersion", 1) >= 2;
            int loaded[numLearn];
            bool factory = ! midiV2;
            for (int i = 0; i < numLearn; ++i)
            {
                loaded[i] = jlimit (-1, 127, (int) state.getProperty (String ("cc_") + learnDef (i).id, midiV2 ? -1 : learnDef (i).defaultCC));
                if (loaded[i] != learnDef (i).defaultCC) factory = false;
            }
            for (int i = 0; i < numLearn; ++i)
                ccMap[i].store (factory ? -1 : loaded[i]);
            // projets d'avant la v1.6 : CRUNCH / SCOOP etaient des inverseurs (0 / 1) -> meme son avec les potards
            // projets d'avant la v2.0 : sens de CRUNCH inverse, VOICE / CLIP a leur valeur par defaut
            // projets des v2.0 et v2.1 : VOICE etait un reglage 0..10
            const int kv = (int) state.getProperty ("knobsVersion", 1);
            if (kv < 4)
                for (int i = 0; i < state.getNumChildren(); ++i)
                {
                    auto c = state.getChild (i);
                    const auto id = c.getProperty ("id").toString();
                    if (id == "voice") c.setProperty ("value", convertVoiceV4 ((float) c.getProperty ("value")), nullptr);
                    if (kv < 3 && (id == "crunch" || id == "scoop"))
                    {
                        float v = (float) c.getProperty ("value");
                        if (kv < 2) v = convertOldSwitch (id.toRawUTF8(), v);
                        if (id == "crunch") v = convertCrunchV3 (v);
                        c.setProperty ("value", v, nullptr);
                    }
                }
            apvts.replaceState (state);
            ++presetCounter;
        }
}

//==============================================================================
AudioProcessorEditor* PickleAudioProcessor::createEditor() { return new PickleAudioProcessorEditor (*this); }

AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new PickleAudioProcessor(); }
