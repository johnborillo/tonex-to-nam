target_sources(NamToTonex
    PRIVATE
        Main.cpp
        MainComponent.cpp
        NamProcessor.cpp
        AudioEngine.cpp
        ToneXAutomator.cpp
)

target_include_directories(NamToTonex
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
