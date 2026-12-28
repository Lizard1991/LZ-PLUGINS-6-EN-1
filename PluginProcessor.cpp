#include "PluginProcessor.h"
#include "PluginEditor.h"

LZPluginsProcessor::LZPluginsProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createParameterLayout())
{
}

LZPluginsProcessor::~LZPluginsProcessor() = default;

juce::AudioProcessorValueTreeState::ParameterLayout LZPluginsProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Módulo 1: Saundy (fase 1)
    layout.add (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "saundy_on", 1 }, "Saundy On", true));
    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "saundy_mix", 1 }, "Saundy Mix", 0.0f, 1.0f, 0.5f));
    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "saundy_fb", 1 }, "Saundy Feedback", 0.0f, 0.95f, 0.4f));
    layout.add (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { "saundy_div", 1 }, "Saundy División",
        juce::StringArray { "1/16", "1/8", "1/4" }, 1));

    // Módulos 2 a 6: pendientes de DSP. Sus parámetros se añadirán cuando
    // tengan procesamiento real, para no exponer controles simulados.

    return layout;
}

void LZPluginsProcessor::prepareToPlay (double sampleRate, int)
{
    saundy.prepare (sampleRate, getTotalNumOutputChannels());
}

bool LZPluginsProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet()  == juce::AudioChannelSet::stereo();
}

void LZPluginsProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (auto ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());

    // Tempo del proyecto de FL Studio (si el host lo informa)
    double tempo = 120.0;
    if (auto* playHead = getPlayHead())
        if (auto info = playHead->getPosition())
            if (auto bpm = info->getBpm())
                tempo = *bpm;

    const bool  on       = apvts.getRawParameterValue ("saundy_on")->load() > 0.5f;
    const float mix      = apvts.getRawParameterValue ("saundy_mix")->load();
    const float fb       = apvts.getRawParameterValue ("saundy_fb")->load();
    const int   division = (int) apvts.getRawParameterValue ("saundy_div")->load();

    saundy.setSettings (on, mix, division, fb, tempo);
    saundy.process (buffer);
}

juce::AudioProcessorEditor* LZPluginsProcessor::createEditor()
{
    return new PluginEditor (*this);
}

void LZPluginsProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void LZPluginsProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

// Punto de entrada que JUCE usa para crear el plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LZPluginsProcessor();
}
