cmake_minimum_required(VERSION 3.25)
project(VocalStabilizer VERSION 0.1.0)

include(FetchContent)

# JUCE via FetchContent (requires internet during first configure)
FetchContent_Declare(juce
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.0
)
FetchContent_MakeAvailable(juce)

# Plugin target
juce_add_plugin(VocalStabilizer
  COMPANY_NAME "Modern Renaissance"
  BUNDLE_ID com.mrnd.vocalstabilizer
  IS_SYNTH FALSE
  NEEDS_MIDI_INPUT FALSE
  NEEDS_MIDI_OUTPUT FALSE
  IS_MIDI_EFFECT FALSE
  COPY_PLUGIN_AFTER_BUILD TRUE
  PLUGIN_MANUFACTURER_CODE MRND
  PLUGIN_CODE VcSt
  FORMATS VST3 Standalone
  PRODUCT_NAME "Vocal Stabilizer"
)

# Resources (cheatsheet.json)
juce_add_binary_data(VS_Assets SOURCES
  resources/cheatsheet.json
)

target_sources(VocalStabilizer PRIVATE
  src/PluginProcessor.cpp
  src/PluginProcessor.h
  src/PluginEditor.cpp
  src/PluginEditor.h
  src/SpectrumAnalyser.cpp
  src/SpectrumAnalyser.h
  src/LookAndFeel.cpp
  src/LookAndFeel.h
)

target_compile_features(VocalStabilizer PRIVATE cxx_std_17)

target_link_libraries(VocalStabilizer PRIVATE
  VS_Assets
  juce::juce_audio_utils
  juce::juce_dsp
  juce::juce_gui_extra
  juce::juce_recommended_config_flags
  juce::juce_recommended_lto_flags
  juce::juce_recommended_warning_flags
)

# Faster iteration: enable hot reload for Standalone if supported
if (MSVC)
  target_compile_options(VocalStabilizer PRIVATE /MP)
endif()
