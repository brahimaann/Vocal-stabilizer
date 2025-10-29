#pragma once
#include <JuceHeader.h>

struct VSLookAndFeel : public juce::LookAndFeel_V4
{
    VSLookAndFeel()
    {
        setColour (juce::Slider::thumbColourId, juce::Colours::aqua);
        setColour (juce::Slider::trackColourId, juce::Colours::aqua.withAlpha (0.3f));
        setColour (juce::Label::textColourId, juce::Colours::white);
        setColour (juce::TextButton::buttonColourId, juce::Colours::black);
        setColour (juce::TextButton::textColourOnId, juce::Colours::white);
        setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    }
};
