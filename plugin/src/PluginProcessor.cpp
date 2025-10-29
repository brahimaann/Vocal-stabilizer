#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace IDs {
    static constexpr auto inGain = "inGain";
    static constexpr auto outGain = "outGain";
}

VocalStabilizerAudioProcessor::VocalStabilizerAudioProcessor()
: AudioProcessor (BusesProperties().withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                                    .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
  apvts (*this, nullptr, "PARAMS", createParameterLayout())
{
    fftFifo.setSize (1, 1 << 12); // 4096 samples FIFO
}

juce::AudioProcessorValueTreeState::ParameterLayout VocalStabilizerAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    params.push_back (std::make_unique<juce::AudioParameterFloat> (IDs::inGain,  "Input",  juce::NormalisableRange<float> (-24.0f, 24.0f), 0.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (IDs::outGain, "Output", juce::NormalisableRange<float> (-24.0f, 24.0f), 0.0f));
    return { params.begin(), params.end() };
}

bool VocalStabilizerAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    // Only allow mono or stereo symmetric I/O
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

void VocalStabilizerAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32) samplesPerBlock;
    spec.numChannels = 1;
}

void VocalStabilizerAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any output channels that didn't contain input data
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    auto inGain  = *apvts.getRawParameterValue (IDs::inGain);
    auto outGain = *apvts.getRawParameterValue (IDs::outGain);

    // Apply input gain, compute RMS, copy mono for FFT
    float sumSquares = 0.0f;
    for (int ch = 0; ch < totalNumInputChannels; ++ch)
    {
        auto* data = buffer.getWritePointer (ch);
        for (int n = 0; n < buffer.getNumSamples(); ++n)
        {
            data[n] *= juce::Decibels::decibelsToGain (inGain);
        }
    }

    // Mixdown to mono and push to FFT fifo, compute RMS on L channel
    auto* left = buffer.getReadPointer (0);
    for (int n = 0; n < buffer.getNumSamples(); ++n)
    {
        float mono = left[n];
        sumSquares += mono * mono;
        pushSamplesForFFT (&mono, 1);
    }

    auto rmsVal = 20.0f * std::log10 (std::sqrt (sumSquares / (float) buffer.getNumSamples()) + 1.0e-9f);
    rms.store (rmsVal);

    // Apply output gain
    for (int ch = 0; ch < totalNumOutputChannels; ++ch)
    {
        auto* data = buffer.getWritePointer (ch);
        for (int n = 0; n < buffer.getNumSamples(); ++n)
        {
            data[n] *= juce::Decibels::decibelsToGain (outGain);
        }
    }
}

void VocalStabilizerAudioProcessor::pushSamplesForFFT (const float* data, int num) noexcept
{
    auto* dst = fftFifo.getWritePointer (0);
    for (int i = 0; i < num; ++i)
    {
        dst[fifoWritePos++] = data[i];
        if (fifoWritePos >= fftFifo.getNumSamples())
            fifoWritePos = 0; // simple ring (reader will handle wrap)
    }
}

void VocalStabilizerAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void VocalStabilizerAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* VocalStabilizerAudioProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor (*this); // swapped by custom editor in PluginEditor.cpp
}
