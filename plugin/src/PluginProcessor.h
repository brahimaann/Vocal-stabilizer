#pragma once
#include <JuceHeader.h>

class VocalStabilizerAudioProcessor : public juce::AudioProcessor
{
public:
    VocalStabilizerAudioProcessor();
    ~VocalStabilizerAudioProcessor() override = default;

    // AudioProcessor overrides
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    // Editor
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    // State
    const juce::String getName() const override { return "Vocal Stabilizer"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }

    // Meter accessors
    std::atomic<float>& getRMS() { return rms; }

    // Spectrum push
    void pushSamplesForFFT (const float* data, int num) noexcept;

private:
    juce::AudioProcessorValueTreeState apvts;
    std::atomic<float> rms { -100.0f };

    // Simple FIFO for spectrum (mono)
    juce::AudioBuffer<float> fftFifo;
    int fifoWritePos = 0;

    juce::dsp::ProcessSpec spec {};

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalStabilizerAudioProcessor)
};
