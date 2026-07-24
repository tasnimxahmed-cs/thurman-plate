#include "PluginEditor.h"

//==============================================================================
ThurmanKnobLookAndFeel::ThurmanKnobLookAndFeel()
{
    setColour (juce::Slider::rotarySliderFillColourId, ThurmanBrand::burntOrange());
    setColour (juce::Slider::rotarySliderOutlineColourId, ThurmanBrand::ash());
    setColour (juce::Slider::thumbColourId, ThurmanBrand::burntOrange());
    setColour (juce::Label::textColourId, ThurmanBrand::cream());
    setColour (juce::ComboBox::backgroundColourId, ThurmanBrand::ashBoard());
    setColour (juce::ComboBox::outlineColourId, ThurmanBrand::wood());
    setColour (juce::ComboBox::textColourId, ThurmanBrand::cream());
    setColour (juce::ComboBox::arrowColourId, ThurmanBrand::burntOrange());
    setColour (juce::PopupMenu::backgroundColourId, ThurmanBrand::charcoal());
    setColour (juce::PopupMenu::textColourId, ThurmanBrand::cream());
    setColour (juce::PopupMenu::highlightedBackgroundColourId, ThurmanBrand::wood());
    setColour (juce::PopupMenu::highlightedTextColourId, ThurmanBrand::cream());
    setColour (juce::TooltipWindow::backgroundColourId, ThurmanBrand::ashBoard());
    setColour (juce::TooltipWindow::textColourId, ThurmanBrand::cream());
    setColour (juce::TooltipWindow::outlineColourId, ThurmanBrand::wood());
}

void ThurmanKnobLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                               float sliderPos, float rotaryStartAngle,
                                               float rotaryEndAngle, juce::Slider&)
{
    const auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (8.0f);
    const auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const auto centre = bounds.getCentre();
    const auto angle  = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    g.setColour (ThurmanBrand::wood());
    g.fillEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

    const float face = radius * 0.80f;
    juce::ColourGradient faceGrad (ThurmanBrand::ashBoard().brighter (0.08f), centre.x, centre.y - face,
                                   ThurmanBrand::charcoal(), centre.x, centre.y + face, false);
    g.setGradientFill (faceGrad);
    g.fillEllipse (centre.x - face, centre.y - face, face * 2.0f, face * 2.0f);

    g.setColour (ThurmanBrand::ash().withAlpha (0.45f));
    g.drawEllipse (centre.x - face, centre.y - face, face * 2.0f, face * 2.0f, 1.2f);

    juce::Path arc;
    arc.addCentredArc (centre.x, centre.y, face * 0.90f, face * 0.90f,
                       0.0f, rotaryStartAngle, angle, true);
    g.setColour (ThurmanBrand::ember());
    g.strokePath (arc, juce::PathStrokeType (2.8f, juce::PathStrokeType::curved,
                                             juce::PathStrokeType::rounded));

    juce::Path pointer;
    const float pointerLen = face * 0.70f;
    pointer.addRoundedRectangle (-1.2f, -pointerLen, 2.4f, pointerLen * 0.70f, 1.0f);
    g.setColour (ThurmanBrand::burntOrange().brighter (0.2f));
    g.fillPath (pointer, juce::AffineTransform::rotation (angle).translated (centre.x, centre.y));

    g.setColour (ThurmanBrand::bark());
    g.fillEllipse (centre.x - 4.5f, centre.y - 4.5f, 9.0f, 9.0f);
    g.setColour (ThurmanBrand::ember().withAlpha (0.8f));
    g.fillEllipse (centre.x - 2.0f, centre.y - 2.0f, 4.0f, 4.0f);
}

void ThurmanKnobLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool,
                                           int, int, int, int, juce::ComboBox& box)
{
    auto bounds = juce::Rectangle<float> (0.0f, 0.0f, (float) width, (float) height).reduced (0.5f);
    g.setColour (ThurmanBrand::ashBoard());
    g.fillRoundedRectangle (bounds, 4.0f);
    g.setColour (ThurmanBrand::wood());
    g.drawRoundedRectangle (bounds, 4.0f, 1.2f);

    const float arrowX = (float) width - 18.0f;
    const float arrowY = (float) height * 0.5f;
    juce::Path arrow;
    arrow.addTriangle (arrowX, arrowY - 3.5f, arrowX + 8.0f, arrowY - 3.5f, arrowX + 4.0f, arrowY + 3.5f);
    g.setColour (box.findColour (juce::ComboBox::arrowColourId));
    g.fillPath (arrow);
}

void ThurmanKnobLookAndFeel::drawPopupMenuBackground (juce::Graphics& g, int width, int height)
{
    g.fillAll (ThurmanBrand::charcoal());
    g.setColour (ThurmanBrand::wood());
    g.drawRect (0, 0, width, height, 1);
}

void ThurmanKnobLookAndFeel::drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& area,
                                                bool isSeparator, bool isActive, bool isHighlighted,
                                                bool isTicked, bool, const juce::String& text,
                                                const juce::String&, const juce::Drawable*,
                                                const juce::Colour*)
{
    if (isSeparator)
    {
        g.setColour (ThurmanBrand::wood());
        g.fillRect (area.reduced (8, 0).withHeight (1).withY (area.getCentreY()));
        return;
    }

    if (isHighlighted && isActive)
    {
        g.setColour (ThurmanBrand::wood());
        g.fillRect (area.reduced (2, 1));
    }

    g.setColour (isActive ? ThurmanBrand::cream() : ThurmanBrand::ash());
    g.setFont (getPopupMenuFont());
    auto textR = area.reduced (12, 0);
    if (isTicked)
    {
        g.setColour (ThurmanBrand::burntOrange());
        g.fillEllipse ((float) textR.getX() - 2.0f, (float) area.getCentreY() - 3.0f, 6.0f, 6.0f);
        textR.removeFromLeft (10);
        g.setColour (isActive ? ThurmanBrand::cream() : ThurmanBrand::ash());
    }
    g.drawText (text, textR, juce::Justification::centredLeft, true);
}

juce::Font ThurmanKnobLookAndFeel::getComboBoxFont (juce::ComboBox&)
{
    return juce::FontOptions (14.0f);
}

juce::Font ThurmanKnobLookAndFeel::getPopupMenuFont()
{
    return juce::FontOptions (14.0f);
}

//==============================================================================
ThurmanPlateAudioProcessorEditor::ThurmanPlateAudioProcessorEditor (ThurmanPlateAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setLookAndFeel (&knobLookAndFeel);

    titleLabel.setText (ThurmanBrand::productLockup, juce::dontSendNotification);
    titleLabel.setJustificationType (juce::Justification::centredLeft);
    titleLabel.setFont (juce::FontOptions (32.0f, juce::Font::bold));
    titleLabel.setColour (juce::Label::textColourId, ThurmanBrand::cream());
    addAndMakeVisible (titleLabel);

    taglineLabel.setText (ThurmanBrand::tagline, juce::dontSendNotification);
    taglineLabel.setJustificationType (juce::Justification::centredLeft);
    taglineLabel.setFont (juce::FontOptions (13.0f));
    taglineLabel.setColour (juce::Label::textColourId, ThurmanBrand::burntOrange());
    addAndMakeVisible (taglineLabel);

    pitchLabel.setText (ThurmanBrand::shortPitch, juce::dontSendNotification);
    pitchLabel.setJustificationType (juce::Justification::centredRight);
    pitchLabel.setFont (juce::FontOptions (13.0f, juce::Font::bold));
    pitchLabel.setColour (juce::Label::textColourId, ThurmanBrand::creamDim());
    addAndMakeVisible (pitchLabel);

    presetLabel.setText ("PRESET", juce::dontSendNotification);
    presetLabel.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    presetLabel.setColour (juce::Label::textColourId, ThurmanBrand::creamDim());
    presetLabel.setJustificationType (juce::Justification::centredLeft);
    presetLabel.setTooltip ("Factory cooks - named starting points for the plate.");
    addAndMakeVisible (presetLabel);

    presetBox.setTextWhenNothingSelected ("Select a cook...");
    presetBox.setTooltip ("Load a factory preset (Brisket Vocal, Pit Snare, ...).");
    presetBox.addItem ("Custom", 1);
    for (int i = 0; i < ThurmanPlateAudioProcessor::getNumFactoryPresets(); ++i)
        presetBox.addItem (ThurmanPlateAudioProcessor::getFactoryPreset (i).name, i + 2);

    refreshPresetCombo();
    presetBox.onChange = [this]
    {
        if (ignorePresetCallback)
            return;

        const int id = presetBox.getSelectedId();
        if (id >= 2)
            processor.applyFactoryPreset (id - 2);
    };
    addAndMakeVisible (presetBox);

    setupKnob (predelaySlider, predelayLabel, "PRE-DELAY",
               "Time before the plate speaks. Higher = more slap between dry hit and wash.");
    setupKnob (decaySlider, decayLabel, "DECAY",
               "How long the chamber rings. Short = tight pit; long = low-and-slow wash.");
    setupKnob (smokeSlider, smokeLabel, "SMOKE",
               "Char and body - saturates the wet path and darkens the reverb chamber.");
    setupKnob (sizzleSlider, sizzleLabel, "SIZZLE",
               "Top-end crackle and air on the wet signal. Fat rendering on the plate.");
    setupKnob (sauceSlider, sauceLabel, "SAUCE",
               "Glaze on the tail - gentle chorus that opens as the hit decays.");
    setupKnob (mixSlider, mixLabel, "MIX",
               "Dry/wet blend. On a send, park near 100%. On an insert, start lower.");

    auto& state = processor.getAPVTS();
    predelayAttachment = std::make_unique<Attachment> (state, ThurmanPlateAudioProcessor::PREDELAY_ID, predelaySlider);
    decayAttachment    = std::make_unique<Attachment> (state, ThurmanPlateAudioProcessor::DECAY_ID,    decaySlider);
    smokeAttachment    = std::make_unique<Attachment> (state, ThurmanPlateAudioProcessor::SMOKE_ID,    smokeSlider);
    sizzleAttachment   = std::make_unique<Attachment> (state, ThurmanPlateAudioProcessor::SIZZLE_ID,   sizzleSlider);
    sauceAttachment    = std::make_unique<Attachment> (state, ThurmanPlateAudioProcessor::SAUCE_ID,    sauceSlider);
    mixAttachment      = std::make_unique<Attachment> (state, ThurmanPlateAudioProcessor::MIX_ID,      mixSlider);

    state.addParameterListener (ThurmanPlateAudioProcessor::PREDELAY_ID, this);
    state.addParameterListener (ThurmanPlateAudioProcessor::DECAY_ID, this);
    state.addParameterListener (ThurmanPlateAudioProcessor::SMOKE_ID, this);
    state.addParameterListener (ThurmanPlateAudioProcessor::SIZZLE_ID, this);
    state.addParameterListener (ThurmanPlateAudioProcessor::SAUCE_ID, this);
    state.addParameterListener (ThurmanPlateAudioProcessor::MIX_ID, this);

    setSize (780, 420);
    setResizable (false, false);
}

ThurmanPlateAudioProcessorEditor::~ThurmanPlateAudioProcessorEditor()
{
    auto& state = processor.getAPVTS();
    state.removeParameterListener (ThurmanPlateAudioProcessor::PREDELAY_ID, this);
    state.removeParameterListener (ThurmanPlateAudioProcessor::DECAY_ID, this);
    state.removeParameterListener (ThurmanPlateAudioProcessor::SMOKE_ID, this);
    state.removeParameterListener (ThurmanPlateAudioProcessor::SIZZLE_ID, this);
    state.removeParameterListener (ThurmanPlateAudioProcessor::SAUCE_ID, this);
    state.removeParameterListener (ThurmanPlateAudioProcessor::MIX_ID, this);
    setLookAndFeel (nullptr);
}

void ThurmanPlateAudioProcessorEditor::setupKnob (juce::Slider& slider, juce::Label& label,
                                                  const juce::String& text, const juce::String& tooltip)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 18);
    slider.setColour (juce::Slider::textBoxTextColourId, ThurmanBrand::cream());
    slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    slider.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (slider);

    label.setText (text, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    label.setColour (juce::Label::textColourId, ThurmanBrand::creamDim());
    label.setTooltip (tooltip);
    // Labels ignore mouse by default; enable so title hover shows the tip.
    label.setInterceptsMouseClicks (true, false);
    addAndMakeVisible (label);
}

void ThurmanPlateAudioProcessorEditor::parameterChanged (const juce::String&, float)
{
    juce::MessageManager::callAsync ([safe = juce::Component::SafePointer<ThurmanPlateAudioProcessorEditor> (this)]
    {
        if (safe == nullptr)
            return;

        if (safe->processor.isRecallingPreset())
        {
            safe->refreshPresetCombo();
            return;
        }

        safe->processor.markPresetCustom();
        safe->refreshPresetCombo();
    });
}

void ThurmanPlateAudioProcessorEditor::refreshPresetCombo()
{
    ignorePresetCallback = true;
    const int idx = processor.getActiveFactoryPresetIndex();
    if (idx >= 0)
        presetBox.setSelectedId (idx + 2, juce::dontSendNotification);
    else
        presetBox.setSelectedId (1, juce::dontSendNotification);
    ignorePresetCallback = false;
}

void ThurmanPlateAudioProcessorEditor::paintSectionLabel (juce::Graphics& g, juce::Rectangle<float> area,
                                                          const juce::String& text, juce::Colour accent)
{
    g.setColour (accent.withAlpha (0.85f));
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText (text, area, juce::Justification::centredLeft, false);
    g.setColour (accent.withAlpha (0.35f));
    g.fillRect (area.getX(), area.getBottom() - 1.0f, area.getWidth() - 8.0f, 1.0f);
}

void ThurmanPlateAudioProcessorEditor::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    juce::ColourGradient bg (ThurmanBrand::pitBlack(), 0.0f, 0.0f,
                             ThurmanBrand::charcoal(), bounds.getWidth() * 0.3f, bounds.getHeight(), false);
    g.setGradientFill (bg);
    g.fillRect (bounds);

    // Soft wood grain
    g.setColour (ThurmanBrand::bark().withAlpha (0.22f));
    for (float x = 0.0f; x < bounds.getWidth(); x += 17.0f)
        g.fillRect (x, 0.0f, 1.2f, bounds.getHeight());

    // Ember glow wash top-right
    juce::ColourGradient ember (ThurmanBrand::burntOrange().withAlpha (0.10f),
                                bounds.getWidth(), 0.0f,
                                juce::Colours::transparentBlack,
                                bounds.getWidth() * 0.45f, bounds.getHeight() * 0.55f, true);
    g.setGradientFill (ember);
    g.fillRect (bounds);

    g.setColour (ThurmanBrand::wood().withAlpha (0.7f));
    g.drawRect (bounds.reduced (5.0f), 1.4f);
    g.setColour (ThurmanBrand::burntOrange().withAlpha (0.25f));
    g.drawRect (bounds.reduced (8.0f), 1.0f);

    // Section captions above knob groups
    auto knobBand = bounds.reduced (24.0f).withTrimmedTop (118.0f).withHeight (28.0f);
    const float third = knobBand.getWidth() / 3.0f;
    paintSectionLabel (g, knobBand.removeFromLeft (third), "TIME", ThurmanBrand::sectionTime());
    paintSectionLabel (g, knobBand.removeFromLeft (third), "FIRE", ThurmanBrand::sectionFire());
    paintSectionLabel (g, knobBand, "FINISH", ThurmanBrand::sectionFinish());
}

void ThurmanPlateAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (24);

    auto header = area.removeFromTop (56);
    auto titles = header.removeFromLeft (header.getWidth() * 2 / 3);
    titleLabel.setBounds (titles.removeFromTop (34));
    taglineLabel.setBounds (titles);
    pitchLabel.setBounds (header);

    area.removeFromTop (8);
    auto presetRow = area.removeFromTop (32);
    presetLabel.setBounds (presetRow.removeFromLeft (64));
    presetBox.setBounds (presetRow.removeFromLeft (280).reduced (0, 2));

    area.removeFromTop (36); // section labels painted in paint()

    auto knobRow = area.removeFromTop (240);
    const int n = 6;
    const int knobW = knobRow.getWidth() / n;

    juce::Slider* sliders[] { &predelaySlider, &decaySlider, &smokeSlider,
                              &sizzleSlider, &sauceSlider, &mixSlider };
    juce::Label*  labels[]  { &predelayLabel, &decayLabel, &smokeLabel,
                              &sizzleLabel, &sauceLabel, &mixLabel };

    for (int i = 0; i < n; ++i)
    {
        auto cell = knobRow.withX (knobRow.getX() + i * knobW).withWidth (knobW).reduced (6, 0);
        labels[i]->setBounds (cell.removeFromTop (22));
        sliders[i]->setBounds (cell);
    }
}
