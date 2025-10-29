#pragma once
#include <JuceHeader.h>

class VocalStabilizerAudioProcessor;

class SpectrumAnalyser : public juce::Component
{
public:
    explicit SpectrumAnalyser (VocalStabilizerAudioProcessor& proc);
    void paint (juce::Graphics& g) override;
    void resized() override {}
    void triggerRepaint() { repaint(); }

private:
    VocalStabilizerAudioProcessor& processor;

    static constexpr int fftOrder = 11; // 2048
    static constexpr int fftSize  = 1 << fftOrder;

    juce::dsp::FFT fft { fftOrder };
    juce::dsp::WindowingFunction<float> window { (size_t) fftSize, juce::dsp::WindowingFunction<float>::blackmanHarris };

    juce::AudioBuffer<float> capture {1, fftSize};
    int writePos = 0;

    juce::HeapBlock<juce::dsp::Complex<float>> fftBuffer;
    std::vector<float> magnitudes;

    void pullFromProcessorFifo();
};
