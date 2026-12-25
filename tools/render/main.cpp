// Captures PNG de la fenetre reelle de Strong Pickle (meme code que le plugin), pour l'apercu et la notice.
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "BinaryData.h"
using namespace juce;
int main (int argc, char** argv)
{
    ScopedJuceInitialiser_GUI init;
    const String out = argc > 1 ? argv[1] : ".";
    PickleAudioProcessor proc;
    proc.prepareToPlay (48000.0, 256);
    std::unique_ptr<AudioProcessorEditor> ed (proc.createEditor());
    auto* ped = static_cast<PickleAudioProcessorEditor*> (ed.get());
    std::printf ("taille par defaut : %d x %d\n", ed->getWidth(), ed->getHeight());

    auto pump = [] (int n) { for (int i = 0; i < n; ++i) MessageManager::getInstance()->runDispatchLoopUntil (40); };
    auto shot = [&] (const String& name, int preset, bool active, bool status, int height)
    {
        ped->setScaledHeight (height);
        ped->forceRenderScale (2.0f);
        proc.applyFactoryPreset (preset);
        proc.setParamValue ("active", active ? 1.f : 0.f);
        AudioBuffer<float> b (2, 256); MidiBuffer m;
        for (int i = 0; i < 20; ++i) { b.clear(); proc.processBlock (b, m); }
        pump (30);
        if (status) proc.setParamValue ("sustain", 6.4f);
        else pump (100);
        pump (12);
        auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 2.0f);
        File f (out + "/" + name + ".png"); f.deleteFile();
        FileOutputStream os (f); PNGImageFormat().writeImageToStream (img, os);
        std::printf ("%s (%d x %d)\n", f.getFullPathName().toRawUTF8(), img.getWidth(), img.getHeight());
    };
    // controle : ouverture d'un ancien projet (v1.9, knobsVersion 2) puis d'un projet v2.0
    {
        auto put = [&] (int kv, float crunch, bool trims)
        {
            XmlElement x ("STRONGPICKLE"); x.setAttribute ("knobsVersion", kv); x.setAttribute ("midiMapVersion", 2);
            auto add = [&] (const char* id, double v) { auto* e = x.createNewChildElement ("PARAM"); e->setAttribute ("id", id); e->setAttribute ("value", v); };
            add ("crunch", crunch); add ("loudness", 7.0); if (trims) { add ("voice", kv < 4 ? 7.5 : 1.0); add ("clip", 5.0); }
            MemoryBlock mb; AudioProcessor::copyXmlToBinary (x, mb); proc.setParamValue ("voice", 1.f); proc.setStateInformation (mb.getData(), (int) mb.getSize());
            std::printf ("etat v%d crunch %.1f -> crunch %.1f loudness %.1f voice %.1f clip %.1f\n", kv, crunch, proc.raw ("crunch"), proc.raw ("loudness"), proc.raw ("voice"), proc.raw ("clip"));
        };
        put (1, 1.0f, false); put (2, 2.0f, false); put (3, 2.0f, true); put (4, 2.0f, true);
    }
    shot ("pickle_default", 0, true,  false, PickleAudioProcessorEditor::defaultH);
    shot ("pickle_status",  0, true,  true,  PickleAudioProcessorEditor::refH);
    shot ("pickle_crunch",  4, true,  false, PickleAudioProcessorEditor::refH);
    shot ("pickle_scoop",   5, true,  false, PickleAudioProcessorEditor::refH);
    shot ("pickle_bypass",  6, false, false, PickleAudioProcessorEditor::refH);
    {
        ped->setScaledHeight (PickleAudioProcessorEditor::refH); ped->forceRenderScale (2.0f);
        proc.applyFactoryPreset (0); proc.setParamValue ("voice", 1.0f); proc.setParamValue ("clip", 4.0f); pump (110);
        auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 2.0f);
        File f (out + "/pickle_voice2.png"); f.deleteFile();
        FileOutputStream os (f); PNGImageFormat().writeImageToStream (img, os);
    }
    shot ("pickle_octave", 12, true,  false, PickleAudioProcessorEditor::refH);           // Fat (haut)
    {
        proc.applyFactoryPreset (12); proc.setParamValue ("octave", 2.0f); pump (20);         // Bright (bas)
        auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 2.0f);
        File f (out + "/pickle_octave_bright.png"); f.deleteFile();
        FileOutputStream os (f); PNGImageFormat().writeImageToStream (img, os);
    }

    // rendu exact de la pedale seule (1235 x 1800), effet actif, octave Fat
    auto exact = [&] (const String& name, int preset, bool active)
    {
        ped->setScaledHeight (900);
        ped->forceRenderScale (2.0f);
        proc.applyFactoryPreset (preset);
        proc.setParamValue ("active", active ? 1.f : 0.f);
        AudioBuffer<float> b (2, 256); MidiBuffer m;
        for (int i = 0; i < 20; ++i) { b.clear(); proc.processBlock (b, m); }
        pump (140);
        auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1800.0f / (float) ed->getHeight());
        File f (out + "/" + name + ".png"); f.deleteFile();
        FileOutputStream os (f); PNGImageFormat().writeImageToStream (img, os);
        std::printf ("%s (%d x %d)\n", f.getFullPathName().toRawUTF8(), img.getWidth(), img.getHeight());
    };
    exact ("pickle_exact", 12, true);
    exact ("pickle_exact_bypass", 0, false);
    {   // tous les potards a midi, VOICE 1, OCTAVE off, effet actif : compare au rendu valide du design v018
        proc.applyFactoryPreset (0); proc.setParamValue ("clip", 5.0f); pump (140);
        auto save = [&] (const String& name)
        {
            auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1800.0f / (float) ed->getHeight());
            File f (out + "/" + name + ".png"); f.deleteFile();
            FileOutputStream os (f); PNGImageFormat().writeImageToStream (img, os);
        };
        proc.setParamValue ("active", 1.f); pump (140); save ("pickle_v018_midi");
        for (float sc : { 1.0f, 1.25f, 1.5f })                                          // fenetre par defaut, ecran a 100 / 125 / 150 %
        {
            ped->setScaledHeight (PickleAudioProcessorEditor::defaultH); ped->forceRenderScale (sc); pump (12);
            auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, sc);
            File f (out + "/pickle_ecran_" + String (roundToInt (sc * 100.0f)) + ".png"); f.deleteFile();
            FileOutputStream os (f); PNGImageFormat().writeImageToStream (img, os);
        }
        ped->setScaledHeight (900); ped->forceRenderScale (2.0f); pump (12);
        proc.setParamValue ("voice", 1.0f); pump (3); save ("pickle_v018_voice2");      // ligne d'etat « Voice  2 »
        proc.setParamValue ("clip", 7.0f); pump (3); save ("pickle_v018_clip");         // ligne d'etat « Clip  70 % »
        proc.applyFactoryPreset (0);
    }

    // animation des inverseurs : chaque image (haut, milieu pendant la bascule, bas) capturee dans la meme fenetre
    {
        ped->setScaledHeight (900); ped->forceRenderScale (2.0f);
        auto cap = [&] (const String& name)
        {
            auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1800.0f / (float) ed->getHeight());
            File f (out + "/" + name + ".png"); f.deleteFile();
            FileOutputStream os (f); PNGImageFormat().writeImageToStream (img, os);
        };
        proc.setParamValue ("octave", 1.0f); proc.setParamValue ("voice", 0.0f); pump (10); cap ("anim_0_haut");
        proc.setParamValue ("octave", 2.0f); proc.setParamValue ("voice", 1.0f); cap ("anim_1_milieu");   // avant les 55 ms
        pump (10); cap ("anim_2_bas");
        proc.setParamValue ("octave", 0.0f); proc.setParamValue ("voice", 0.0f); pump (10); cap ("anim_3_octave_off");
    }

    // les 6 potards nh::Knob en mouvement (GIF de controle : lent, rapide, tres rapide, arret)
    {
        ped->setScaledHeight (900); ped->forceRenderScale (2.0f);
        proc.applyFactoryPreset (0); pump (10);
        int n = 0;
        auto cap = [&]
        {
            auto img = ed->createComponentSnapshot ({ 80, 60, 457, 350 }, true, 1.0f);
            File f (out + "/knob_" + String (n++).paddedLeft ('0', 4) + ".png"); f.deleteFile();
            FileOutputStream os (f); PNGImageFormat().writeImageToStream (img, os);
        };
        auto sweep = [&] (float from, float to, int frames)
        {
            for (int i = 0; i <= frames; ++i)
            {
                const float v = from + (to - from) * (float) i / (float) frames;
                proc.setParamValue ("crunch", v); proc.setParamValue ("scoop", 10.0f - v);
                proc.setParamValue ("loudness", v); proc.setParamValue ("sustain", 10.0f - v); proc.setParamValue ("filter", v); proc.setParamValue ("clip", v);
                MessageManager::getInstance()->runDispatchLoopUntil (34);
                cap();
            }
        };
        sweep (0.0f, 10.0f, 60);   // lent (2 s)
        sweep (10.0f, 0.0f, 15);   // rapide (0,5 s)
        sweep (0.0f, 10.0f, 5);    // tres rapide
        for (int i = 0; i < 10; ++i) { MessageManager::getInstance()->runDispatchLoopUntil (34); cap(); }   // arret : net
    }

    // menu clic droit (design Octopus, NineHandsMenu.h) : rendu hors ecran avec le meme LookAndFeel que le plugin
    {
        NineHandsMenu::MenuLnf lnf;
        lnf.f = { Typeface::createSystemTypefaceFor (BinaryData::PoppinsRegular_ttf, BinaryData::PoppinsRegular_ttfSize),
                  Typeface::createSystemTypefaceFor (BinaryData::PoppinsMedium_ttf, BinaryData::PoppinsMedium_ttfSize),
                  Typeface::createSystemTypefaceFor (BinaryData::PoppinsBold_ttf, BinaryData::PoppinsBold_ttfSize) };
        struct It { String text; bool sep, sub, ticked, active, hi; };
        auto render = [&] (const String& name, const String& title, const String& subtitle, int ico, const std::vector<It>& items, int hiIndex)
        {
            NineHandsMenu::Header hd (lnf.f, ico, Colour (0xff8ee06a), title, subtitle);
            int w = 0, h = 0; hd.getIdealSize (w, h);
            const int border = lnf.getPopupMenuBorderSize();
            int totalH = border * 2 + h + 11, maxW = w;
            for (auto& it : items) { int iw, ih; lnf.getIdealPopupMenuItemSize (it.text, it.sep, 0, iw, ih); totalH += ih; maxW = jmax (maxW, iw + (it.sub ? 20 : 0)); }
            maxW += border * 2;
            Image img (Image::ARGB, maxW * 2, totalH * 2, true);
            Graphics g (img); g.addTransform (AffineTransform::scale (2.0f));
            lnf.drawPopupMenuBackground (g, maxW, totalH);
            int y = border;
            hd.setSize (maxW - border * 2, h);
            { Graphics::ScopedSaveState ss (g); g.setOrigin (border, y); hd.paint (g); }
            y += h;
            lnf.drawPopupMenuItem (g, { border, y, maxW - border * 2, 11 }, true, true, false, false, false, {}, {}, nullptr, nullptr); y += 11;
            for (size_t i = 0; i < items.size(); ++i)
            {
                const auto& it = items[i]; int iw, ih; lnf.getIdealPopupMenuItemSize (it.text, it.sep, 0, iw, ih);
                lnf.drawPopupMenuItem (g, { border, y, maxW - border * 2, ih }, it.sep, it.active, (int) i == hiIndex, it.ticked, it.sub, it.text, {}, nullptr, nullptr);
                y += ih;
            }
            File f (out + "/" + name + ".png"); f.deleteFile();
            FileOutputStream os (f); PNGImageFormat().writeImageToStream (img, os);
            std::printf ("%s\n", f.getFullPathName().toRawUTF8());
        };
        render ("pickle_menu", "Strong Pickle", "Jumbo fuzz  v" JucePlugin_VersionString, NineHandsMenu::icoPedal,
                { { "Factory presets", false, true, false, true }, { "Load user preset", false, true, false, true }, { "Save user preset", false, true, false, true },
                  { "", true }, { "Settings", false, true, false, true }, { "", true }, { "MIDI", false, true, false, true }, { "", true },
                  { "Plugin size", false, true, false, true }, { "Glow intensity", false, true, false, true } }, 4);
        render ("pickle_menu_knob", "Clip", "MIDI: not assigned", NineHandsMenu::icoKnob,
                { { "MIDI Learn: Clip", false, false, false, true }, { "Clear MIDI: Clip", false, false, false, false },
                  { "Cancel MIDI learn", false, false, false, false } }, 0);
        render ("pickle_menu_size", "Plugin size", "Window", NineHandsMenu::icoSize,
                { { "60 %  (default)", false, false, true, true }, { "75 %", false, false, false, true }, { "100 %", false, false, false, true },
                  { "", true }, { "Default size (new windows)", false, true, false, true } }, 1);
    }

    // test pedale d'expression : course 2..116 sur CC 21 (sustain)
    {
        proc.ccMap[1].store (21);                       // assignation faite comme par le MIDI Learn
        auto sendCC = [&] (int v)
        {
            AudioBuffer<float> b (2, 256); MidiBuffer m; m.addEvent (MidiMessage::controllerEvent (1, 21, v), 0);
            proc.processBlock (b, m);
            for (int k = 0; k < 20; ++k) { MidiBuffer e; b.clear(); proc.processBlock (b, e); }
            pump (3);
            return proc.raw ("sustain");
        };
        const float a = sendCC (2), c = sendCC (116), mid = sendCC (59);
        std::printf ("pedale 2..116 -> sustain %.2f / %.2f, mi-course %.2f\n", a, c, mid);
    }
    ed.reset();
    return 0;
}
