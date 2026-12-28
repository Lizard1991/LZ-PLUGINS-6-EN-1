#pragma once
#include <JuceHeader.h>
#include <array>
#include "PluginProcessor.h"

class PluginEditor : public juce::AudioProcessorEditor
{
public:
    explicit PluginEditor (LZPluginsProcessor&);
    ~PluginEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    class PanelBackground : public juce::Component
    {
    public:
        void paint (juce::Graphics& g) override
        {
            auto b = getLocalBounds().toFloat().reduced (2.0f);
            g.setColour (juce::Colour (0xff141414));
            g.fillRoundedRectangle (b, 12.0f);
            g.setColour (juce::Colour (0xffffd500));
            g.drawRoundedRectangle (b, 12.0f, 1.5f);
        }
    };

    void layoutSaundy (juce::Rectangle<int> body);

    LZPluginsProcessor& processor;

    juce::Label titleLabel, subtitleLabel;
    std::array<PanelBackground, 6> panels;
    std::array<juce::Label, 6> moduleTitles, moduleBadges;
    std::array<juce::TextEditor, 6> moduleTaglines;

    // Módulo 1: Saundy (fase 1, funcional)
    juce::ToggleButton saundyOn { "Activo" };
    juce::Slider saundyMix, saundyFeedback;
    juce::ComboBox saundyDivision;
    juce::Label saundyMixLabel, saundyFeedbackLabel, saundyDivisionLabel;

    juce::AudioProcessorValueTreeState::ButtonAttachment   saundyOnAtt;
    juce::AudioProcessorValueTreeState::SliderAttachment   saundyMixAtt;
    juce::AudioProcessorValueTreeState::SliderAttachment   saundyFeedbackAtt;
    juce::AudioProcessorValueTreeState::ComboBoxAttachment saundyDivisionAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginEditor)
};
