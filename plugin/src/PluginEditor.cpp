#include "PluginEditor.h"
#include "PluginProcessor.h"
#include "SpectrumAnalyser.h"

using juce::Justification;

VocalStabilizerAudioProcessorEditor::VocalStabilizerAudioProcessorEditor (VocalStabilizerAudioProcessor& p)
: AudioProcessorEditor (&p), processor (p)
{
    setSize (720, 420);

    analyser = std::make_unique<SpectrumAnalyser> (processor);

    addAndMakeVisible (overlayToggle);
    overlayToggle.onClick = [this]
    {
        overlayVisible = overlayToggle.getToggleState();
        repaint();
    };

    inGain.setSliderStyle (juce::Slider::LinearVertical);
    inGain.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 18);
    outGain.setSliderStyle (juce::Slider::LinearVertical);
    outGain.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 18);
    addAndMakeVisible (inGain);
    addAndMakeVisible (outGain);

    inAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.getAPVTS(), "inGain",  inGain);
    outAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.getAPVTS(), "outGain", outGain);

    startTimerHz (30);
}

void VocalStabilizerAudioProcessorEditor::resized()
{
    auto r = getLocalBounds().reduced (10);
    auto top = r.removeFromTop (30);
    overlayToggle.setBounds (top.removeFromRight (40));

    auto left = r.removeFromLeft (80);
    inGain.setBounds (left.removeFromTop (r.getHeight()/2).reduced (4));
    outGain.setBounds (left.reduced (4));

    analyser->setBounds (r.reduced (4));
    addAndMakeVisible (*analyser);
}

void VocalStabilizerAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::black);

    if (overlayVisible)
    {
        auto bounds = getLocalBounds().reduced (8);
        auto overlay = bounds.removeFromRight (int (bounds.getWidth() * 0.33f));
        g.setColour (juce::Colours::white.withAlpha (0.08f));
        g.fillRect (overlay);
        g.setColour (juce::Colours::white);
        g.drawText ("UX Guide — Beginner: Use Input to hit -12 dB RMS, then add a touch of Comp. De‑Ess if ‘s’ is harsh.",
                    overlay.reduced (10), Justification::topLeft, true);
    }

    // Simple RMS readout
    g.setColour (juce::Colours::white.withAlpha (0.7f));
    g.drawFittedText ("RMS: " + juce::String (processor.getRMS().load(), 1) + " dBFS",
                      juce::Rectangle<int> (10, 4, 200, 24), Justification::left, 1);
}

void VocalStabilizerAudioProcessorEditor::timerCallback()
{
    if (analyser)
        analyser->triggerRepaint();
    repaint();
}
