#include <gtest/gtest.h>

// Minimal JUCE initialisation shim so AudioBuffer<float> and juce::String are
// available without spinning up a full JUCEApplication.
#include <JuceHeader.h>

#include "NamProcessor.h"
#include "AudioEngine.h"

// ─────────────────────────────────────────────────────────────────────────────
// NamProcessor tests
// ─────────────────────────────────────────────────────────────────────────────

TEST(NamProcessorTest, InitiallyNotLoaded)
{
    NamProcessor proc;
    EXPECT_FALSE(proc.isModelLoaded());
}

TEST(NamProcessorTest, LoadNonexistentFile)
{
    NamProcessor proc;
    EXPECT_FALSE(proc.loadModel("nonexistent.nam"));
    EXPECT_FALSE(proc.isModelLoaded());
}

TEST(NamProcessorTest, PrepareToProcess)
{
    NamProcessor proc;
    // Should not throw or crash
    EXPECT_NO_THROW(proc.prepareToProcess(44100.0, 512));
}

TEST(NamProcessorTest, ProcessWithoutModel)
{
    NamProcessor proc;
    proc.prepareToProcess(44100.0, 512);

    // Fill buffer with a known value
    juce::AudioBuffer<float> buffer(2, 512);
    buffer.clear();
    buffer.setSample(0, 0, 0.5f);
    buffer.setSample(1, 0, 0.5f);

    // Processing without a loaded model must not crash and must leave the
    // buffer unchanged.
    EXPECT_NO_THROW(proc.process(buffer));

    EXPECT_FLOAT_EQ(buffer.getSample(0, 0), 0.5f);
    EXPECT_FLOAT_EQ(buffer.getSample(1, 0), 0.5f);
}

// ─────────────────────────────────────────────────────────────────────────────
// AudioEngine tests
// ─────────────────────────────────────────────────────────────────────────────

TEST(AudioEngineTest, GetAvailableDevices)
{
    AudioEngine engine;

    // In a headless CI environment these may be empty, but the calls must not
    // crash and must return a StringArray.
    juce::StringArray inputs  = engine.getAvailableInputDevices();
    juce::StringArray outputs = engine.getAvailableOutputDevices();

    // Just verify the types are correct (size may be 0 in headless)
    EXPECT_GE(inputs.size(),  0);
    EXPECT_GE(outputs.size(), 0);
}

TEST(AudioEngineTest, SetDeviceNames)
{
    AudioEngine engine;

    // Setting device names for non-existent virtual devices must not crash.
    EXPECT_NO_THROW(engine.setInputDeviceName("VB-Audio Virtual Cable"));
    EXPECT_NO_THROW(engine.setOutputDeviceName("VB-Audio Virtual Cable"));
}
