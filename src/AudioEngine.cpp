#include <JuceHeader.h>
#include "AudioEngine.h"

AudioEngine::AudioEngine()
{
    // Initialise with default devices; 0 input / 0 output channels at this
    // stage – the MainComponent owns the actual audio callbacks through
    // juce::AudioAppComponent.
    deviceManager.initialiseWithDefaultDevices(2, 2);
}

void AudioEngine::setInputDeviceName(const juce::String& name)
{
    auto setup = deviceManager.getAudioDeviceSetup();
    setup.inputDeviceName = name;
    deviceManager.setAudioDeviceSetup(setup, true);
}

void AudioEngine::setOutputDeviceName(const juce::String& name)
{
    auto setup = deviceManager.getAudioDeviceSetup();
    setup.outputDeviceName = name;
    deviceManager.setAudioDeviceSetup(setup, true);
}

juce::StringArray AudioEngine::getAvailableInputDevices() const
{
    juce::StringArray devices;

    if (auto* currentType = deviceManager.getCurrentDeviceTypeObject())
    {
        devices = currentType->getDeviceNames(true /* wantInputNames */);
    }
    else
    {
        // Fall back: iterate all registered device types
        for (auto* type : deviceManager.getAvailableDeviceTypes())
            devices.addArray(type->getDeviceNames(true));
    }

    return devices;
}

juce::StringArray AudioEngine::getAvailableOutputDevices() const
{
    juce::StringArray devices;

    if (auto* currentType = deviceManager.getCurrentDeviceTypeObject())
    {
        devices = currentType->getDeviceNames(false /* wantInputNames */);
    }
    else
    {
        for (auto* type : deviceManager.getAvailableDeviceTypes())
            devices.addArray(type->getDeviceNames(false));
    }

    return devices;
}
