#include "PluginEditor.h"

namespace
{
    const juce::Colour kYellow   (0xffffd500);
    const juce::Colour kGrey     (0xff2a2a2a);
    const juce::Colour kLabel    (0xffd0d0d0);
    const juce::Colour kBlack    (0xff050505);
}

PluginEditor::PluginEditor (LZPluginsProcessor& p)
    : AudioProcessorEditor (&p),
      processor (p),
      saundyOnAtt       (p.apvts, "saundy_on",  saundyOn),
      saundyMixAtt      (p.apvts, "saundy_mix", saundyMix),
      saundyFeedbackAtt (p.apvts, "saundy_fb",  saundyFeedback),
      saundyDivisionAtt (p.apvts, "saundy_div", saundyDivision)
{
    setSize (960, 600);

    const char* names[6] = { "Saundy", "VoxFreak", "Pumperduck", "808PRO", "VOXGOD PRO", "ELIXIR" };
    const char* taglines[6] = {
        "Eco y stutter sincronizados al BPM. Reverse vocal: pendiente.",
        "Pincel sobre palabras: reverse, swells, stutters y más. Pendiente.",
        "Sidechain, bombeo y trémolo a tempo o por MIDI. Pendiente.",
        "Bajos y 808 con pegada: saturación, subgraves y punch. Pendiente.",
        "Cadena vocal para música urbana: EQ, compresor, de-esser y reverb. Pendiente.",
        "Volumen, pegada y anchura sin clipping. Pendiente."
    };

    titleLabel.setText ("LZ PLUGINS", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions (34.0f, juce::Font::bold)));
    titleLabel.setColour (juce::Label::textColourId, kYellow);

    subtitleLabel.setText ("CREA  •  MEZCLA  •  PRODUCE", juce::dontSendNotification);
    subtitleLabel.setFont (juce::Font (juce::FontOptions (13.0f)));
    subtitleLabel.setColour (juce::Label::textColourId, kLabel);

    addAndMakeVisible (titleLabel);
    addAndMakeVisible (subtitleLabel);

    for (int i = 0; i < 6; ++i)
    {
        auto idx = (size_t) i;

        addAndMakeVisible (panels[idx]);

        moduleTitles[idx].setText (names[i], juce::dontSendNotification);
        moduleTitles[idx].setFont (juce::Font (juce::FontOptions (22.0f, juce::Font::bold)));
        moduleTitles[idx].setColour (juce::Label::textColourId, juce::Colours::white);

        moduleTaglines[idx].setMultiLine (true, true);
        moduleTaglines[idx].setReadOnly (true);
        moduleTaglines[idx].setScrollbarsShown (false);
        moduleTaglines[idx].setText (taglines[i], false);
        moduleTaglines[idx].setColour (juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
        moduleTaglines[idx].setColour (juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        moduleTaglines[idx].setColour (juce::TextEditor::focusedOutlineColourId, juce::Colours::transparentBlack);
        moduleTaglines[idx].setColour (juce::TextEditor::textColourId, kLabel);
        moduleTaglines[idx].setFont (juce::Font (juce::FontOptions (13.0f)));
        moduleTaglines[idx].setWantsKeyboardFocus (false);

        moduleBadges[idx].setText (i == 0 ? "FASE 1" : "PENDIENTE", juce::dontSendNotification);
        moduleBadges[idx].setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
        moduleBadges[idx].setJustificationType (juce::Justification::centred);
        moduleBadges[idx].setColour (juce::Label::textColourId, i == 0 ? kYellow : juce::Colours::grey);
        moduleBadges[idx].setColour (juce::Label::outlineColourId, i == 0 ? kYellow : juce::Colours::grey);

        addAndMakeVisible (moduleTitles[idx]);
        addAndMakeVisible (moduleTaglines[idx]);
        addAndMakeVisible (moduleBadges[idx]);
    }

    // Controles de Saundy
    saundyOn.setColour (juce::ToggleButton::tickColourId, kYellow);
    saundyOn.setColour (juce::ToggleButton::textColourId, juce::Colours::white);

    for (auto* slider : { &saundyMix, &saundyFeedback })
    {
        slider->setSliderStyle (juce::Slider::RotaryVerticalDrag);
        slider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 18);
        slider->setColour (juce::Slider::rotarySliderFillColourId, kYellow);
        slider->setColour (juce::Slider::rotarySliderOutlineColourId, kGrey);
        slider->setColour (juce::Slider::thumbColourId, juce::Colours::white);
        slider->setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
        slider->setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    }

    saundyDivision.addItem ("1/16", 1);
    saundyDivision.addItem ("1/8", 2);
    saundyDivision.addItem ("1/4", 3);
    saundyDivision.setColour (juce::ComboBox::backgroundColourId, kGrey);
    saundyDivision.setColour (juce::ComboBox::textColourId, juce::Colours::white);
    saundyDivision.setColour (juce::ComboBox::outlineColourId, kYellow);

    saundyMixLabel.setText ("Mezcla", juce::dontSendNotification);
    saundyFeedbackLabel.setText ("Feedback", juce::dontSendNotification);
    saundyDivisionLabel.setText ("División", juce::dontSendNotification);

    for (auto* lbl : { &saundyMixLabel, &saundyFeedbackLabel, &saundyDivisionLabel })
    {
        lbl->setJustificationType (juce::Justification::centred);
        lbl->setColour (juce::Label::textColourId, kLabel);
        lbl->setFont (juce::Font (juce::FontOptions (13.0f)));
    }

    addAndMakeVisible (saundyOn);
    addAndMakeVisible (saundyMix);
    addAndMakeVisible (saundyFeedback);
    addAndMakeVisible (saundyDivision);
    addAndMakeVisible (saundyMixLabel);
    addAndMakeVisible (saundyFeedbackLabel);
    addAndMakeVisible (saundyDivisionLabel);
}

PluginEditor::~PluginEditor() = default;

void PluginEditor::paint (juce::Graphics& g)
{
    g.fillAll (kBlack);
}

void PluginEditor::resized()
{
    auto area = getLocalBounds().reduced (16);

    auto header = area.removeFromTop (64);
    titleLabel.setBounds (header.removeFromTop (38));
    subtitleLabel.setBounds (header);
    area.removeFromTop (10);

    constexpr int gap = 12;
    const int cellW = (area.getWidth()  - 2 * gap) / 3;
    const int cellH = (area.getHeight() - gap) / 2;

    for (int i = 0; i < 6; ++i)
    {
        const int col = i % 3;
        const int row = i / 3;
        auto idx = (size_t) i;

        juce::Rectangle<int> cell (area.getX() + col * (cellW + gap),
                                   area.getY() + row * (cellH + gap),
                                   cellW, cellH);
        panels[idx].setBounds (cell);
        moduleBadges[idx].setBounds (cell.getRight() - 118, cell.getY() + 10, 104, 20);

        auto inner = cell.reduced (14, 10);
        moduleTitles[idx].setBounds (inner.removeFromTop (30).withTrimmedRight (120));
        moduleTaglines[idx].setBounds (inner.removeFromTop (44));

        if (i == 0)
            layoutSaundy (inner);
    }
}

void PluginEditor::layoutSaundy (juce::Rectangle<int> body)
{
    auto top = body.removeFromTop (26);
    saundyOn.setBounds (top.removeFromLeft (120));

    body.removeFromTop (8);

    auto knobs = body.removeFromBottom (150);
    const int colW = knobs.getWidth() / 3;

    auto c1 = knobs.removeFromLeft (colW);
    saundyMixLabel.setBounds (c1.removeFromTop (20));
    saundyMix.setBounds (c1.reduced (4));

    auto c2 = knobs.removeFromLeft (colW);
    saundyFeedbackLabel.setBounds (c2.removeFromTop (20));
    saundyFeedback.setBounds (c2.reduced (4));

    auto c3 = knobs;
    saundyDivisionLabel.setBounds (c3.removeFromTop (20));
    saundyDivision.setBounds (c3.withSizeKeepingCentre (140, 28));
}
