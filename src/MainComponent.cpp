#include <JuceHeader.h>
#include "MainComponent.h"

MainComponent::MainComponent()
{
    // Status label
    statusLabel.setText("No .nam file loaded.", juce::dontSendNotification);
    statusLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(statusLabel);

    // Load button
    loadButton.onClick = [this] { loadNamFile(); };
    addAndMakeVisible(loadButton);

    // Capture button – disabled until a model is loaded
    captureButton.setEnabled(false);
    captureButton.onClick = [this] { startCapture(); };
    addAndMakeVisible(captureButton);

    setSize(480, 200);

    // Request stereo in / stereo out
    setAudioChannels(2, 2);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

// ── Audio callbacks ────────────────────────────────────────────────────────────

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    namProcessor.prepareToProcess(sampleRate, samplesPerBlockExpected);
}

void MainComponent::releaseResources()
{
    // Nothing to release for the processor itself
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (namProcessor.isModelLoaded())
    {
        // Process the buffer through the NAM model in-place
        namProcessor.process(*bufferToFill.buffer);
    }
    else
    {
        // Pass audio through unchanged when no model is loaded
        // (bufferToFill.buffer already contains the input from the device)
    }
}

// ── Component overrides ────────────────────────────────────────────────────────

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void MainComponent::resized()
{
    auto area = getLocalBounds().reduced(16);

    statusLabel  .setBounds(area.removeFromTop(40));
    area.removeFromTop(8);
    loadButton   .setBounds(area.removeFromTop(40));
    area.removeFromTop(8);
    captureButton.setBounds(area.removeFromTop(40));
}

// ── Private helpers ────────────────────────────────────────────────────────────

void MainComponent::loadNamFile()
{
    auto chooser = std::make_shared<juce::FileChooser>(
        "Select a .nam file",
        juce::File::getSpecialLocation(juce::File::userHomeDirectory),
        "*.nam");

    chooser->launchAsync(
        juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& fc)
        {
            auto result = fc.getResult();
            if (result == juce::File{})
                return; // user cancelled

            if (namProcessor.loadModel(result.getFullPathName()))
            {
                statusLabel.setText("Loaded: " + result.getFileName(),
                                    juce::dontSendNotification);
                captureButton.setEnabled(true);
            }
            else
            {
                statusLabel.setText("Failed to load: " + result.getFileName(),
                                    juce::dontSendNotification);
                captureButton.setEnabled(false);
            }
        });
}

void MainComponent::startCapture()
{
    statusLabel.setText("Capture started…", juce::dontSendNotification);
    // Phase 2 / 3: ToneXAutomator will be invoked here
}
