#pragma once
#include <cstring>

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <atomic>
#include "PickleDSP.h"
#include "NineHandsPresets.h"
#include "NineHandsSize.h"

//==============================================================================
// STRONG PICKLE (NINE HANDS | DSP) - fuzz.
// Voir PickleDSP.h.
//==============================================================================

struct PicklePreset
{
    const char* name;
    float loudness, sustain, filter;   // 0..10 comme sur la pedale
    float crunch, scoop;               // petits potards 0..10 (v2.0 : crunch vers la droite = plus compresse)
    int   octave = 0;                  // 0 = off, 1 = Fat, 2 = Bright (v1.4, inverseur 3 positions)
};

class PickleAudioProcessor : public juce::AudioProcessor,
                             private juce::AsyncUpdater,
                             private juce::Timer
{
public:
    PickleAudioProcessor();
    ~PickleAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Strong Pickle"; }
    bool acceptsMidi() const override  { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    static int getNumFactoryPresets();
    static const PicklePreset& getFactoryPreset (int index);
    int getNumPrograms() override { return getNumFactoryPresets(); }
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override { applyFactoryPreset (index); }
    const juce::String getProgramName (int index) override { return getFactoryPreset (index).name; }
    void changeProgramName (int, const juce::String&) override {}
    void applyFactoryPreset (int index);

    void writePreset (juce::XmlElement&) const;        // presets du dossier choisi (NineHandsPresets.h)
    void readPreset (const juce::XmlElement&);

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void setParamValue (const juce::String& id, float plain);

    // anti-gel : pointeurs des parametres mis en cache au demarrage (aucune recherche par chaine dans processBlock)
    // les numRamped premiers = potards, dans l'ordre de rampedId() (lus par index dans processBlock)
    enum RawIndex { rLoudness, rSustain, rFilter, rCrunch, rScoop, rClip, rActive, rMidiFsMode, rGate, rOctave, rVoice, numRaw };
    float rawAt (int i) const { return rawPtr[i]->load (std::memory_order_relaxed); }
    float raw (const char* id) const
    {
        for (int i = 0; i < numRaw; ++i)
            if (std::strcmp (id, rawIds[i]) == 0) return rawAt (i);
        return apvts.getRawParameterValue (id)->load();
    }
    static constexpr const char* rawIds[numRaw] = { "loudness", "sustain", "filter", "crunch", "scoop", "clip", "active", "midiFsMode", "gate", "octave", "voice" };
    std::atomic<float>* rawPtr[numRaw] {};

    static juce::StringArray gateNames() { return { "Off", "Light", "Medium", "Strong" }; }
    static juce::StringArray octaveNames() { return { "Off", "Fat", "Bright" }; }   // inverseur OCTAVE : milieu / haut / bas
    static juce::StringArray voiceNames()  { return { "1", "2" }; }                 // v2.2 : inverseur VOICE : haut / bas

    // ---- informations pour la fenetre ----
    NineHandsSize::OwnSize ownSize;          // taille choisie pour cette fenêtre, enregistrée avec le projet
    std::atomic<int> currentPreset { 0 };      // 0.. usine, puis userIndex / editedIndex de NineHandsPresets.h
    std::atomic<int> presetCounter { 0 };
    NineHandsPresets::Library presets { JucePlugin_Name, [this] (juce::XmlElement& x) { writePreset (x); }, [this] (const juce::XmlElement& x) { readPreset (x); },
                                        [this] { currentPreset = NineHandsPresets::userIndex; ++presetCounter; }, [] (NineHandsPresets::Library& l) { l.importSlots (l.appData().getChildFile ("Strong Pickle").getChildFile ("UserPresets.xml")); } };
    std::atomic<int> lastMidiCC { -1 }, lastMidiValue { 0 }, lastMidiProgram { -1 }, midiCounter { 0 };

    enum MidiMap { ccLoudness = 20, ccSustain = 21, ccFilter = 22, ccCrunch = 23, ccScoop = 24, ccBypassFs = 25, ccOctave = 26 };
    static constexpr int numKnobs = 3;              // grands potards (LOUDNESS, SUSTAIN, FILTER)
    static constexpr int numSmallKnobs = 3;         // petits potards CRUNCH, SCOOP (v1.6), CLIP (v2.2)
    static constexpr int numRamped = numKnobs + numSmallKnobs;   // commandes continues (MIDI, pedale d'expression)
    static const char* knobId (int i);
    static const char* rampedId (int i);            // 0-5 : loudness, sustain, filter, crunch, scoop, clip (potards de l'editeur)

    // MIDI Learn : toutes les commandes de la facade (meme ordre que la file anti-gel queuedId)
    enum LearnType { learnContinuous, learnToggle, learnFootswitch };
    struct LearnDef { const char* id; const char* name; int defaultCC; int type; };   // defaultCC : ancienne table d'usine, sert seulement a reconnaitre les anciens projets jamais modifies (rien n'est assigne d'office)
    static constexpr int numLearn = 9;              // potards, puis footswitch et inverseurs ; l'etat les enregistre par nom (cc_<id>)
    enum LearnIndex { lFoot = numRamped, lOctave, lVoice };
    static const LearnDef& learnDef (int i);
    std::atomic<int> ccMap[numLearn];
    std::atomic<int> learnTarget { -1 };
    std::atomic<int> lastLearned { -1 };
    void resetMidiMap();

private:
    void handleMidi (juce::MidiBuffer& midi);
    void setParamFromAudio (int queueIndex, float plain);   // thread audio : met en file, applique sur le thread de messages
    void timerCallback() override;                          // anti-gel : vide la file (aucun appel a l'hote depuis l'audio)
    static constexpr int numQueued = numLearn;
    std::atomic<float> pendingValue[numQueued];
    std::atomic<bool>  pendingSet[numQueued];
    void handleAsyncUpdate() override;
    float mapCC (int knob, float raw01);

    pickle::Engine engine;
    double sr = 48000.0;

    // pedale d'expression : rampe lineaire vers chaque nouvelle valeur sur l'intervalle mesure entre deux CC
    struct ExprRamp
    {
        bool  active = false;
        float value = 0.0f, target = 0.0f, step = 0.0f;
        int   left = 0;
        juce::int64 lastTime = 0;
        int   msb = -1;
        float lo = 1.0f, hi = 0.0f;
    } ramps[numRamped];
    juce::int64 sampleClock = 0;
    int prevFsCC[numLearn] {};
    std::atomic<int> pendingPreset { -1 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PickleAudioProcessor)
};
