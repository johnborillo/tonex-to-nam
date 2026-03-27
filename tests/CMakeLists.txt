cmake_minimum_required(VERSION 3.22)

include(FetchContent)

# ── GoogleTest ────────────────────────────────────────────────────────────────
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
    GIT_SHALLOW    TRUE
)
# Prevent GoogleTest from overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# ── Test executable ───────────────────────────────────────────────────────────
add_executable(NamToTonexTests
    NamProcessorTest.cpp
    # Compile the units under test directly into the test binary
    ${CMAKE_SOURCE_DIR}/src/NamProcessor.cpp
    ${CMAKE_SOURCE_DIR}/src/AudioEngine.cpp
)

# Generate the per-target JuceHeader.h so <JuceHeader.h> resolves for this target
juce_generate_juce_header(NamToTonexTests)

target_include_directories(NamToTonexTests
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(NamToTonexTests
    PRIVATE
        GTest::gtest_main
        NeuralAmpModelerCore
        # JUCE modules needed by the classes under test
        juce::juce_audio_utils
        juce::juce_gui_basics
        juce::juce_audio_processors
        juce::juce_dsp
)

target_compile_definitions(NamToTonexTests
    PRIVATE
        JUCE_STANDALONE_APPLICATION=1
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

include(GoogleTest)
gtest_discover_tests(NamToTonexTests)
