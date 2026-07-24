#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "ThurmanBrand.h"

//==============================================================================
class ThurmanKnobLookAndFeel  : public juce::LookAndFeel_V4
{
public:
    ThurmanKnobLookAndFeel();

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider& slider) override;

    void drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                       int buttonX, int buttonY, int buttonW, int buttonH,
                       juce::ComboBox& box) override;

    void drawPopupMenuBackground (juce::Graphics& g, int width, int height) override;
    void drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& area,
                            bool isSeparator, bool isActive, bool isHighlighted,
                            bool isTicked, bool hasSubMenu,
                            const juce::String& text, const juce::String& shortcutKeyText,
                            const juce::Drawable* icon, const juce::Colour* textColour) override;

    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getPopupMenuFont() override;
};

//==============================================================================
class ThurmanPlateAudioProcessorEditor  : public juce::AudioProcessorEditor,
                                          private juce::AudioProcessorValueTreeState::Listener
{
public:
    explicit ThurmanPlateAudioProcessorEditor (ThurmanPlateAudioProcessor&);
    ~ThurmanPlateAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void setupKnob (juce::Slider& slider, juce::Label& label,
                    const juce::String& text, const juce::String& tooltip);
    void parameterChanged (const juce::String& parameterID, float newValue) override;
    void refreshPresetCombo();
    void paintSectionLabel (juce::Graphics& g, juce::Rectangle<float> area,
                            const juce::String& text, juce::Colour accent);

    ThurmanPlateAudioProcessor& processor;
    ThurmanKnobLookAndFeel knobLookAndFeel;
    juce::TooltipWindow tooltipWindow { this, 450 };

    juce::ComboBox presetBox;
    juce::Label    presetLabel;

    juce::Slider predelaySlider, decaySlider, smokeSlider, sizzleSlider, sauceSlider, mixSlider;
    juce::Label  predelayLabel,  decayLabel,  smokeLabel,  sizzleLabel,  sauceLabel,  mixLabel;

    juce::Label titleLabel, taglineLabel, pitchLabel;

    using Attachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<Attachment> predelayAttachment, decayAttachment, smokeAttachment,
                                sizzleAttachment, sauceAttachment, mixAttachment;

    bool ignorePresetCallback = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ThurmanPlateAudioProcessorEditor)
};
