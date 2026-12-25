cmake_minimum_required(VERSION 3.22)

# macOS : binaire universel (Apple Silicon + Intel), macOS 10.13 minimum (a fixer AVANT project())
if(APPLE)
  set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE)
  set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "" FORCE)
endif()

project(StrongPickle VERSION 2.4.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Windows : runtime C++ statique (pas de redistribuable Visual C++ a installer)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# JUCE : dossier local si JUCE_DIR est fourni, sinon telechargement automatique
set(JUCE_DIR "" CACHE PATH "Copie locale de JUCE (optionnel)")
if(JUCE_DIR AND EXISTS "${JUCE_DIR}/CMakeLists.txt")
  add_subdirectory(${JUCE_DIR} JUCE)
else()
  include(FetchContent)
  # archive zip (pas de git : le clonage a echoue chez l'utilisateur), ou dossier JUCE/ a cote de ce fichier
  if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    set(FETCHCONTENT_SOURCE_DIR_JUCE "${CMAKE_CURRENT_SOURCE_DIR}/JUCE")
  endif()
  FetchContent_Declare(JUCE
    URL https://github.com/juce-framework/JUCE/archive/refs/tags/8.0.15.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
  FetchContent_MakeAvailable(JUCE)
endif()

# visuel integre au plugin (aucun fichier externe a l'execution)
juce_add_binary_data(StrongPickleAssets SOURCES
  background.png
  ui/pickle_couronne.png ui/pickle_centre.png ui/pickle_reflet.png ui/pickle_indicateur.png
  ui/scoop_couronne.png ui/scoop_centre.png ui/scoop_reflet.png ui/scoop_indicateur.png
  ui/led_bypass_on_glow.png ui/led_octave_on_glow.png ui/pickle_glow_green.png
  ui/octave_switch_top.png ui/octave_switch_mid.png ui/octave_switch_bottom.png
  ui/voice_switch_top.png ui/voice_switch_bottom.png
  Poppins-Medium.ttf Poppins-Bold.ttf Poppins-Light.ttf Poppins-Regular.ttf)
set_target_properties(StrongPickleAssets PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

juce_add_plugin(StrongPickle
  COMPANY_NAME "Nine Hands DSP"
  PLUGIN_MANUFACTURER_CODE Wiga
  PLUGIN_CODE WgSp
  BUNDLE_ID com.studiowiga.strongpickle
  FORMATS VST3
  VST3_CATEGORIES Fx Distortion
  PRODUCT_NAME "Strong Pickle"
  VERSION ${PROJECT_VERSION}
  DESCRIPTION "Jumbo fuzz - single pedal format"
  IS_SYNTH FALSE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT FALSE
  IS_MIDI_EFFECT FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS FALSE
  COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(StrongPickle PRIVATE PluginProcessor.cpp PluginEditor.cpp)


# verrou de taille de la fenetre du DAW (jamais sous 60 %, jamais au-dela de 150 %)
if(APPLE)
  target_sources(StrongPickle PRIVATE WindowMinSize.mm)
  target_link_libraries(StrongPickle PRIVATE "-framework Cocoa")
else()
  target_sources(StrongPickle PRIVATE WindowMinSize.cpp)
endif()
if(WIN32)
  target_link_libraries(StrongPickle PRIVATE comctl32 user32)
endif()
if(MSVC)
  target_compile_options(StrongPickle PRIVATE /utf-8)
endif()

target_compile_definitions(StrongPickle PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(StrongPickle
  PRIVATE
    StrongPickleAssets
    juce::juce_audio_utils
  PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags)
