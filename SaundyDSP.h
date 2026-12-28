#pragma once
#include <JuceHeader.h>

// Módulo Saundy, fase 1: eco/stutter con delay sincronizado al tempo.
// Pendiente (fase 2): reverse vocal, reverse reverb, captura de fragmento
// y suavizado de parámetros.
class SaundyDSP
{
public:
    void prepare (double sampleRate, int numChannels)
    {
        sr = sampleRate;
        const int maxSamples = juce::roundToInt (sr * 2.0) + 1; // hasta 2 s de delay
        buffer.setSize (numChannels, maxSamples);
        buffer.clear();
        writePos = 0;
    }

    // divisionIndex: 0 = 1/16, 1 = 1/8, 2 = 1/4 (en negras)
    void setSettings (bool shouldProcess, float mixAmount, int divisionIndex,
                      float feedbackAmount, double bpm)
    {
        enabled  = shouldProcess;
        mix      = juce::jlimit (0.0f, 1.0f, mixAmount);
        feedback = juce::jlimit (0.0f, 0.95f, feedbackAmount);

        static const double beatsPerDivision[] = { 0.25, 0.5, 1.0 };
        const double beats = beatsPerDivision[juce::jlimit (0, 2, divisionIndex)];
        const double seconds = beats * 60.0 / juce::jmax (20.0, bpm);

        delaySamples = juce::jlimit (1, buffer.getNumSamples() - 1,
                                     juce::roundToInt (seconds * sr));
    }

    void process (juce::AudioBuffer<float>& audio)
    {
        if (! enabled || buffer.getNumChannels() == 0)
            return;

        const int numCh  = juce::jmin (audio.getNumChannels(), buffer.getNumChannels());
        const int numSmp = audio.getNumSamples();
        const int len    = buffer.getNumSamples();

        for (int s = 0; s < numSmp; ++s)
        {
            const int readPos = (writePos - delaySamples + len) % len;

            for (int ch = 0; ch < numCh; ++ch)
            {
                const float in      = audio.getSample (ch, s);
                const float delayed = buffer.getSample (ch, readPos);

                buffer.setSample (ch, writePos, in + delayed * feedback);
                audio.setSample (ch, s, in * (1.0f - mix) + delayed * mix);
            }

            writePos = (writePos + 1) % len;
        }
    }

private:
    double sr = 44100.0;
    juce::AudioBuffer<float> buffer;
    int writePos = 0;
    int delaySamples = 1;
    bool enabled = true;
    float mix = 0.5f;
    float feedback = 0.4f;
};
