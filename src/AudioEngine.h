#pragma once

#include <JuceHeader.h>

/** Thin wrapper around juce::AudioDeviceManager that lets the application
 *  enumerate and select audio devices, including virtual loopback devices
 *  such as VB-Audio Cable (Windows) or BlackHole / Loopback (macOS). */
class AudioEngine
{
public:
    AudioEngine();
    ~AudioEngine() = default;

    /** Select the virtual input device by name. */
    void setInputDeviceName(const juce::String& name);

    /** Select the virtual output device by name. */
    void setOutputDeviceName(const juce::String& name);

    /** Returns the names of all available audio input devices. */
    juce::StringArray getAvailableInputDevices()  const;

    /** Returns the names of all available audio output devices. */
    juce::StringArray getAvailableOutputDevices() const;

    /** Access the underlying device manager (e.g. to attach audio sources). */
    juce::AudioDeviceManager& getDeviceManager() { return deviceManager; }

private:
    juce::AudioDeviceManager deviceManager;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioEngine)
};
