# Outil hors plugin : compile le processeur + la fenetre de STRONG PICKLE sous Linux et exporte des captures PNG (apercu, notice)
cmake_minimum_required(VERSION 3.22)
project(PickleRender VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)
add_subdirectory(${JUCE_DIR} JUCE)
set(W ${CMAKE_CURRENT_SOURCE_DIR}/../..)
juce_add_binary_data(StrongPickleAssets SOURCES
  ${W}/background.png
  ${W}/ui/pickle_couronne.png ${W}/ui/pickle_centre.png ${W}/ui/pickle_reflet.png ${W}/ui/pickle_indicateur.png
  ${W}/ui/scoop_couronne.png ${W}/ui/scoop_centre.png ${W}/ui/scoop_reflet.png ${W}/ui/scoop_indicateur.png
  ${W}/ui/led_bypass_on_glow.png ${W}/ui/led_octave_on_glow.png ${W}/ui/pickle_glow_green.png
  ${W}/ui/octave_switch_top.png ${W}/ui/octave_switch_mid.png ${W}/ui/octave_switch_bottom.png
  ${W}/ui/voice_switch_top.png ${W}/ui/voice_switch_bottom.png
  ${W}/Poppins-Medium.ttf ${W}/Poppins-Bold.ttf ${W}/Poppins-Light.ttf ${W}/Poppins-Regular.ttf)
juce_add_console_app(PickleRender PRODUCT_NAME "PickleRender")
target_sources(PickleRender PRIVATE main.cpp ${W}/PluginProcessor.cpp ${W}/PluginEditor.cpp ${W}/WindowMinSize.cpp)
target_include_directories(PickleRender PRIVATE ${W})
target_compile_definitions(PickleRender PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_ALSA=0 JUCE_JACK=0
  JUCE_USE_XRANDR=0 JUCE_USE_XINERAMA=0 JUCE_USE_XCURSOR=0 JUCE_USE_XSHM=0 JucePlugin_Name="Strong Pickle" JucePlugin_Build_VST3=0
  JucePlugin_VersionString="2.3.0" JUCE_STANDALONE_APPLICATION=1 JUCE_MODAL_LOOPS_PERMITTED=1)
target_link_libraries(PickleRender PRIVATE StrongPickleAssets juce::juce_audio_utils juce::juce_recommended_config_flags)
