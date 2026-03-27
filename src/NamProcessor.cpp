#include <JuceHeader.h>
#include "NamProcessor.h"

#include <stdexcept>
#include <vector>

bool NamProcessor::loadModel(const juce::String& filePath)
{
    try
    {
        auto newModel = nam::get_dsp(filePath.toStdString());
        if (newModel == nullptr)
            return false;

        model       = std::move(newModel);
        modelLoaded = true;

        // Prime the model with the current stream settings if already prepared
        model->SetSampleRate(sampleRate);

        return true;
    }
    catch (const std::exception& e)
    {
        // Log to JUCE's debug output; don't propagate to the audio thread
        DBG("NamProcessor::loadModel exception: " << e.what());
        model.reset();
        modelLoaded = false;
        return false;
    }
    catch (...)
    {
        DBG("NamProcessor::loadModel: unknown exception");
        model.reset();
        modelLoaded = false;
        return false;
    }
}

void NamProcessor::process(juce::AudioBuffer<float>& buffer)
{
    if (!modelLoaded || model == nullptr)
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples  = buffer.getNumSamples();

    if (numSamples == 0 || numChannels == 0)
        return;

    // NAM DSP operates on a single channel (mono); we process channel 0 and
    // copy the result to any additional output channels.
    try
    {
        float* channelData = buffer.getWritePointer(0);

        // nam::DSP::process expects non-const float* input and output pointers
        // and a frame count.
        model->process(channelData, channelData, numSamples);
        model->finalize_(numSamples);

        // Duplicate the processed mono signal to all remaining channels
        for (int ch = 1; ch < numChannels; ++ch)
            buffer.copyFrom(ch, 0, buffer, 0, 0, numSamples);
    }
    catch (const std::exception& e)
    {
        DBG("NamProcessor::process exception: " << e.what());
    }
    catch (...)
    {
        DBG("NamProcessor::process: unknown exception");
    }
}

bool NamProcessor::isModelLoaded() const
{
    return modelLoaded;
}

void NamProcessor::prepareToProcess(double newSampleRate, int newBlockSize)
{
    sampleRate = newSampleRate;
    blockSize  = newBlockSize;

    if (model != nullptr)
        model->SetSampleRate(sampleRate);
}
