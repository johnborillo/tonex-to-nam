#pragma once

#include <JuceHeader.h>
#include <memory>

// NeuralAmpModelerCore – provides nam::DSP and nam::get_dsp()
// Requires the NeuralAmpModelerCore library to be linked.
#include <NAM/dsp.h>

class NamProcessor
{
public:
    NamProcessor()  = default;
    ~NamProcessor() = default;

    /** Load a .nam model file from the given path.
     *  Returns true on success, false if the file cannot be read or parsed. */
    bool loadModel(const juce::String& filePath);

    /** Process @p buffer in-place through the loaded NAM model.
     *  If no model is loaded the buffer is left unchanged. */
    void process(juce::AudioBuffer<float>& buffer);

    /** Returns true when a model has been successfully loaded. */
    bool isModelLoaded() const;

    /** Inform the processor of the upcoming stream format. */
    void prepareToProcess(double sampleRate, int blockSize);

private:
    std::unique_ptr<nam::DSP> model;
    double sampleRate { 44100.0 };
    int    blockSize  { 512     };
    bool   modelLoaded{ false   };
};
