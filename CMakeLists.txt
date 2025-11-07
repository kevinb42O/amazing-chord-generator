cmake_minimum_required(VERSION 3.15)

project(AmazingChordGenerator VERSION 1.0.0)

# Add JUCE
add_subdirectory(JUCE)

# VST3 SDK
juce_add_plugin(AmazingChordGenerator
    COMPANY_NAME "YourStudio"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT TRUE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Ystd
    PLUGIN_CODE Achg
    FORMATS VST3 Standalone
    PRODUCT_NAME "Amazing Chord Generator")

target_sources(AmazingChordGenerator
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/ChordEngine.cpp)

target_compile_definitions(AmazingChordGenerator
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(AmazingChordGenerator
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
