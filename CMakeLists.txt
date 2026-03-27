cmake_minimum_required(VERSION 3.22)

project(NamToTonex VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# ── JUCE ──────────────────────────────────────────────────────────────────────
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        7.0.9
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

# ── NeuralAmpModelerCore ───────────────────────────────────────────────────────
FetchContent_Declare(
    NeuralAmpModelerCore
    GIT_REPOSITORY https://github.com/sdatkinson/NeuralAmpModelerCore.git
    GIT_TAG        v0.0.3
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(NeuralAmpModelerCore)

# ── JUCE standalone application target ────────────────────────────────────────
juce_add_gui_app(NamToTonex
    PRODUCT_NAME     "NAM to ToneX Converter"
    VERSION          "1.0.0"
)

target_compile_definitions(NamToTonex
    PRIVATE
        JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:NamToTonex,JUCE_PRODUCT_NAME>"
        JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:NamToTonex,JUCE_VERSION>"
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

target_link_libraries(NamToTonex
    PRIVATE
        juce::juce_audio_utils
        juce::juce_gui_basics
        juce::juce_audio_processors
        juce::juce_dsp
        NeuralAmpModelerCore
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

add_subdirectory(src)
add_subdirectory(tests)
