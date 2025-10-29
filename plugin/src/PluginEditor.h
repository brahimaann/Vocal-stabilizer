#pragma once
#include <JuceHeader.h>

class VocalStabilizerAudioProcessor;
class SpectrumAnalyser;

class VocalStabilizerAudioProcessorEditor : public juce::AudioProcessorEditor,
                                            private juce::Timer
{
public:
    explicit VocalStabilizerAudioProcessorEditor (VocalStabilizerAudioProcessor&);
    ~VocalStabilizerAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    VocalStabilizerAudioProcessor& processor;
    std::unique_ptr<SpectrumAnalyser> analyser;

    juce::ToggleButton overlayToggle { "?" };
    bool overlayVisible { false };

    juce::Slider inGain, outGain;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> inAttach, outAttach;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalStabilizerAudioProcessorEditor)
};
