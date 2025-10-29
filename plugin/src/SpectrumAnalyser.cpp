#include "SpectrumAnalyser.h"
#include "PluginProcessor.h"

SpectrumAnalyser::SpectrumAnalyser (VocalStabilizerAudioProcessor& proc)
: processor (proc)
{
    fftBuffer.allocate (fftSize);
    magnitudes.resize (fftSize / 2, -100.0f);
}

void SpectrumAnalyser::pullFromProcessorFifo()
{
    // For the starter, we sample processor's internal mono FIFO by copying a window.
    // (A production version should share a lock-free queue.)
    extern juce::AudioBuffer<float> getUnsafeFifo (VocalStabilizerAudioProcessor&);
    // Not implemented; simplified: do nothing special here, just skip (placeholder).
}

void SpectrumAnalyser::paint (juce::Graphics& g)
{
    g.setColour (juce::Colours::black);
    g.fillAll (juce::Colours::black);

    // Placeholder noise curve to show layout if no audio is wired yet
    // In a real build, you would copy a 2048-sample block from processor's FIFO here.
    juce::AudioBuffer<float> temp (1, fftSize);
    temp.clear();
    // (In the processor we already push samples; for simplicity we won't read them here.)

    // Create a fake lowpass to visualize shape until FIFO sharing is wired:
    for (int i = 0; i < fftSize; ++i)
        temp.setSample (0, i, std::sin (2.0 * juce::MathConstants<double>::pi * (double) i / 64.0) * 0.125f);

    // Copy to fftBuffer
    for (int i = 0; i < fftSize; ++i)
        fftBuffer[i] = { temp.getSample (0, i) * window.getWindowingTable()[i], 0.0f };

    fft.performRealOnlyForwardTransform (reinterpret_cast<float*> (fftBuffer.getData()));

    // compute magnitudes (dB)
    auto* re = reinterpret_cast<float*> (fftBuffer.getData());
    juce::Path p;
    auto bounds = getLocalBounds().toFloat().reduced (6.0f);
    auto w = bounds.getWidth();
    auto h = bounds.getHeight();

    p.startNewSubPath (bounds.getX(), bounds.getBottom());
    int numBins = fftSize / 2;
    for (int i = 1; i < numBins; ++i)
    {
        float mag = std::abs (re[i]);
        float db  = juce::Decibels::gainToDecibels (mag + 1.0e-9f);
        float norm = juce::jlimit (0.0f, 1.0f, (db + 100.0f) / 100.0f); // 0..1
        float x = bounds.getX() + (w * (float) i / (float) numBins);
        float y = bounds.getY() + (1.0f - norm) * h;
        p.lineTo (x, y);
    }
    p.lineTo (bounds.getRight(), bounds.getBottom());

    g.setColour (juce::Colours::darkgrey);
    // grid
    for (int i = 0; i <= 10; ++i)
    {
        auto gx = bounds.getX() + w * (float) i / 10.0f;
        g.drawVerticalLine ((int) gx, bounds.getY(), bounds.getBottom());
    }
    for (int i = 0; i <= 4; ++i)
    {
        auto gy = bounds.getY() + h * (float) i / 4.0f;
        g.drawHorizontalLine ((int) gy, bounds.getX(), bounds.getRight());
    }

    g.setColour (juce::Colours::aqua);
    g.strokePath (p, juce::PathStrokeType (2.0f));
}
