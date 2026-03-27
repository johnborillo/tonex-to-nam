#pragma once

#include <JuceHeader.h>
#include "NamProcessor.h"
#include "AudioEngine.h"

class MainComponent : public juce::AudioAppComponent
{
public:
    MainComponent();
    ~MainComponent() override;

    // juce::AudioAppComponent overrides
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void releaseResources() override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;

    // juce::Component override
    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    void loadNamFile();
    void startCapture();

    juce::TextButton loadButton   { "Load .nam File" };
    juce::TextButton captureButton{ "Start Capture"  };
    juce::Label      statusLabel;

    NamProcessor namProcessor;
    AudioEngine  audioEngine;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
