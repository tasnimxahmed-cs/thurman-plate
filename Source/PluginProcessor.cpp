#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
namespace
{
    const ThurmanPlateAudioProcessor::FactoryPreset kFactoryPresets[]
    {
        // name,                preMs, decay, smoke, sizzle, sauce, mix
        { "Init Cook",           10.0f, 2.00f, 25.0f, 35.0f, 20.0f, 50.0f },
        { "Brisket Vocal",       28.0f, 2.40f, 42.0f, 28.0f, 18.0f, 32.0f },
        { "Pit Snare",            8.0f, 1.15f, 30.0f, 55.0f, 12.0f, 28.0f },
        { "Midnight Pad",        40.0f, 6.50f, 55.0f, 18.0f, 40.0f, 55.0f },
        { "Hot Link Guitar",     14.0f, 1.80f, 48.0f, 45.0f, 22.0f, 35.0f },
        { "Smokehouse Ballad",   35.0f, 3.80f, 60.0f, 22.0f, 28.0f, 40.0f },
        { "Charcoal Slap",        5.0f, 0.65f, 20.0f, 62.0f,  8.0f, 22.0f },
        { "Glazed Plate",        18.0f, 2.80f, 35.0f, 40.0f, 55.0f, 45.0f },
        { "Low & Slow",          50.0f, 8.00f, 70.0f, 12.0f, 30.0f, 60.0f },
        { "Send - Full Wet",     12.0f, 2.20f, 38.0f, 38.0f, 25.0f, 100.0f },
    };
}

int ThurmanPlateAudioProcessor::getNumFactoryPresets() noexcept
{
    return static_cast<int> (std::size (kFactoryPresets));
}

const ThurmanPlateAudioProcessor::FactoryPreset& ThurmanPlateAudioProcessor::getFactoryPreset (int index) noexcept
{
    jassert (juce::isPositiveAndBelow (index, getNumFactoryPresets()));
    return kFactoryPresets[static_cast<size_t> (juce::jlimit (0, getNumFactoryPresets() - 1, index))];
}

//==============================================================================
ThurmanPlateAudioProcessor::ThurmanPlateAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "ThurmanPlateParams", createParameterLayout())
{
    predelayParam = apvts.getRawParameterValue (PREDELAY_ID);
    decayParam    = apvts.getRawParameterValue (DECAY_ID);
    smokeParam    = apvts.getRawParameterValue (SMOKE_ID);
    sizzleParam   = apvts.getRawParameterValue (SIZZLE_ID);
    sauceParam    = apvts.getRawParameterValue (SAUCE_ID);
    mixParam      = apvts.getRawParameterValue (MIX_ID);

    // Soft asymmetric-ish char: tanh with a touch of even-ish warmth via bias in process.
    smokeShaper.functionToUse = [] (float x)
    {
        // Slight positive bias into tanh = warmer even harmonics under drive.
        return std::tanh (x * 1.05f + 0.03f) - std::tanh (0.03f);
    };
}

ThurmanPlateAudioProcessor::~ThurmanPlateAudioProcessor() = default;

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout ThurmanPlateAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { PREDELAY_ID, 1 }, "Pre-Delay",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 10.0f,
        juce::AudioParameterFloatAttributes().withLabel ("ms")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { DECAY_ID, 1 }, "Decay",
        juce::NormalisableRange<float> (0.1f, 10.0f, 0.01f, 0.4f), 2.0f,
        juce::AudioParameterFloatAttributes().withLabel ("s")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { SMOKE_ID, 1 }, "Smoke",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 25.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { SIZZLE_ID, 1 }, "Sizzle",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 35.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { SAUCE_ID, 1 }, "Sauce",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 20.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { MIX_ID, 1 }, "Mix",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 50.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    return { params.begin(), params.end() };
}

void ThurmanPlateAudioProcessor::setParameterValue (const juce::String& paramId, float value)
{
    if (auto* p = apvts.getParameter (paramId))
    {
        const float norm = p->convertTo0to1 (value);
        p->beginChangeGesture();
        p->setValueNotifyingHost (norm);
        p->endChangeGesture();
    }
}

void ThurmanPlateAudioProcessor::applyFactoryPreset (int index)
{
    if (! juce::isPositiveAndBelow (index, getNumFactoryPresets()))
        return;

    recallingPreset = true;
    const auto& pr = getFactoryPreset (index);
    setParameterValue (PREDELAY_ID, pr.predelayMs);
    setParameterValue (DECAY_ID,    pr.decaySec);
    setParameterValue (SMOKE_ID,    pr.smoke);
    setParameterValue (SIZZLE_ID,   pr.sizzle);
    setParameterValue (SAUCE_ID,    pr.sauce);
    setParameterValue (MIX_ID,      pr.mix);
    activePresetIndex = index;

    // Clear the recall flag after queued parameter listener callbacks have run.
    juce::MessageManager::callAsync ([this]
    {
        recallingPreset = false;
    });
}

//==============================================================================
const juce::String ThurmanPlateAudioProcessor::getName() const { return JucePlugin_Name; }

bool ThurmanPlateAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool ThurmanPlateAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool ThurmanPlateAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double ThurmanPlateAudioProcessor::getTailLengthSeconds() const
{
    const float decay = decayParam != nullptr ? decayParam->load() : 2.0f;
    const float preMs = predelayParam != nullptr ? predelayParam->load() : 10.0f;
    return static_cast<double> (decay + preMs * 0.001f + 0.75f);
}

int ThurmanPlateAudioProcessor::getNumPrograms()
{
    return getNumFactoryPresets();
}

int ThurmanPlateAudioProcessor::getCurrentProgram()
{
    return juce::jmax (0, activePresetIndex);
}

void ThurmanPlateAudioProcessor::setCurrentProgram (int index)
{
    applyFactoryPreset (index);
}

const juce::String ThurmanPlateAudioProcessor::getProgramName (int index)
{
    if (juce::isPositiveAndBelow (index, getNumFactoryPresets()))
        return getFactoryPreset (index).name;
    return {};
}

void ThurmanPlateAudioProcessor::changeProgramName (int, const juce::String&) {}

//==============================================================================
void ThurmanPlateAudioProcessor::rebuildEarlyTapSamples()
{
    const auto maxDelay = static_cast<float> (juce::jmax (1, earlyDelay.getMaximumDelayInSamples() - 1));

    for (int t = 0; t < numEarlyTaps; ++t)
    {
        const float samples = earlyTapMs[static_cast<size_t> (t)] * 0.001f
                              * static_cast<float> (currentSampleRate);
        earlyTapSamples[static_cast<size_t> (t)] = juce::jlimit (1.0f, maxDelay, samples);
    }
}

void ThurmanPlateAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    currentBlockSize  = juce::jmax (1, samplesPerBlock);

    juce::dsp::ProcessSpec spec;
    spec.sampleRate       = currentSampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (currentBlockSize);
    spec.numChannels      = static_cast<juce::uint32> (juce::jmax (2, getTotalNumOutputChannels()));

    const int maxPreDelay = juce::roundToInt (0.12 * currentSampleRate) + 1;
    preDelay.setMaximumDelayInSamples (maxPreDelay);
    preDelay.prepare (spec);
    preDelay.reset();

    // Early reflections up to ~50 ms + headroom
    const int maxEarly = juce::roundToInt (0.08 * currentSampleRate) + 1;
    earlyDelay.setMaximumDelayInSamples (maxEarly);
    earlyDelay.prepare (spec);
    earlyDelay.reset();
    rebuildEarlyTapSamples();

    plateReverb.prepare (spec);
    {
        juce::dsp::Reverb::Parameters p;
        p.roomSize = 0.65f;
        p.damping  = 0.30f;
        p.wetLevel = 1.0f;
        p.dryLevel = 0.0f;
        p.width    = 1.0f;
        plateReverb.setParameters (p);
    }

    smokeDrive.prepare (spec);
    smokeDrive.setRampDurationSeconds (0.03);
    smokeLowMid.prepare (spec);
    smokeShaper.prepare (spec);
    smokeLowpass.prepare (spec);
    sizzleShelf.prepare (spec);

    sauceChorus.prepare (spec);
    sauceChorus.setRate (0.5f);
    sauceChorus.setCentreDelay (7.5f);
    sauceChorus.setFeedback (0.05f);
    sauceChorus.setDepth (0.25f);
    sauceChorus.setMix (0.0f);

    dryWetMixer.prepare (spec);
    dryWetMixer.setMixingRule (juce::dsp::DryWetMixingRule::linear);
    dryWetMixer.setWetMixProportion (0.5f);

    const int chans = juce::jmax (2, getTotalNumOutputChannels());
    // Extra block headroom so hosts that overrun maximumBlockSize rarely allocate on the audio thread.
    const int scratchSamples = currentBlockSize * 2;
    dryBuffer.setSize (chans, scratchSamples, false, true, true);
    earlyScratch.setSize (chans, scratchSamples, false, true, true);

    const float smoothSec = 0.05f;
    smoothPredelaySamples.reset (currentSampleRate, smoothSec);
    smoothMix.reset (currentSampleRate, smoothSec);
    smoothSauceDepth.reset (currentSampleRate, smoothSec);
    smoothSmokeMakeup.reset (currentSampleRate, smoothSec);

    envAttackCoef  = 1.0f - std::exp (-1.0f / (0.002f * static_cast<float> (currentSampleRate)));
    envReleaseCoef = 1.0f - std::exp (-1.0f / (0.180f * static_cast<float> (currentSampleRate)));
    wetEnv = 0.0f;

    updateParametersFromAPVTS();
    smoothPredelaySamples.setCurrentAndTargetValue (smoothPredelaySamples.getTargetValue());
    smoothMix.setCurrentAndTargetValue (smoothMix.getTargetValue());
    smoothSauceDepth.setCurrentAndTargetValue (smoothSauceDepth.getTargetValue());
    smoothSmokeMakeup.setCurrentAndTargetValue (smoothSmokeMakeup.getTargetValue());
}

void ThurmanPlateAudioProcessor::releaseResources()
{
    preDelay.reset();
    earlyDelay.reset();
    plateReverb.reset();
    smokeDrive.reset();
    smokeLowMid.reset();
    smokeShaper.reset();
    smokeLowpass.reset();
    sizzleShelf.reset();
    sauceChorus.reset();
    dryWetMixer.reset();
    wetEnv = 0.0f;
}

bool ThurmanPlateAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

//==============================================================================
void ThurmanPlateAudioProcessor::updateReverbSettings (float decaySeconds, float smoke01, float sizzle01)
{
    // Skewed map: mid decays feel useful; extremes still reach short/long.
    const float t = juce::jlimit (0.1f, 10.0f, decaySeconds);
    const float roomSize = juce::jmap (std::pow ((t - 0.1f) / 9.9f, 0.65f), 0.0f, 1.0f, 0.18f, 0.96f);

    // Smoke darkens the chamber (more HF damping). Sizzle opens the lid slightly.
    const float damping = juce::jlimit (0.12f, 0.85f, 0.22f + smoke01 * 0.48f - sizzle01 * 0.18f);

    auto p = plateReverb.getParameters();
    p.roomSize = roomSize;
    p.damping  = damping;
    p.wetLevel = 1.0f;
    p.dryLevel = 0.0f;
    p.width    = juce::jlimit (0.75f, 1.0f, 0.85f + sizzle01 * 0.15f);
    plateReverb.setParameters (p);

    // More smoke > slightly stronger early "metal slap" in the blend.
    earlyMix = 0.28f + smoke01 * 0.12f;
}

void ThurmanPlateAudioProcessor::updateSmokeFilters (float smoke01)
{
    const float driveGain = juce::Decibels::decibelsToGain (smoke01 * 11.0f);
    smokeDrive.setGainLinear (juce::jmax (0.15f, driveGain)); // keep a little always-on path

    const float bumpDb = smoke01 * 5.0f;
    *smokeLowMid.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter (
        currentSampleRate, 320.0f, 0.65f,
        juce::Decibels::decibelsToGain (bumpDb));

    // Pit darkness: stronger smoke pulls a low-pass down toward ~6-12 kHz.
    const float cutoff = juce::jmap (smoke01, 0.0f, 1.0f, 16000.0f, 5500.0f);
    *smokeLowpass.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass (
        currentSampleRate, cutoff, 0.707f);

    smoothSmokeMakeup.setTargetValue (juce::Decibels::decibelsToGain (-smoke01 * 3.5f));
}

void ThurmanPlateAudioProcessor::updateSizzleFilter (float sizzle01)
{
    const float shelfDb = sizzle01 * 8.5f;
    *sizzleShelf.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf (
        currentSampleRate, 4800.0f, 0.7f,
        juce::Decibels::decibelsToGain (shelfDb));
}

void ThurmanPlateAudioProcessor::updateParametersFromAPVTS()
{
    if (predelayParam == nullptr || decayParam == nullptr || smokeParam == nullptr
        || sizzleParam == nullptr || sauceParam == nullptr || mixParam == nullptr)
        return;

    const float predelayMs = predelayParam->load();
    const float decaySec   = decayParam->load();
    const float smoke01    = juce::jlimit (0.0f, 1.0f, smokeParam->load() * 0.01f);
    const float sizzle01   = juce::jlimit (0.0f, 1.0f, sizzleParam->load() * 0.01f);
    const float sauce01    = juce::jlimit (0.0f, 1.0f, sauceParam->load() * 0.01f);
    const float mix01      = juce::jlimit (0.0f, 1.0f, mixParam->load() * 0.01f);

    const float maxDelay = static_cast<float> (juce::jmax (0, preDelay.getMaximumDelayInSamples() - 1));
    const float delaySamples = juce::jlimit (0.0f, maxDelay,
                                             predelayMs * 0.001f * static_cast<float> (currentSampleRate));
    smoothPredelaySamples.setTargetValue (delaySamples);
    smoothMix.setTargetValue (mix01);
    smoothSauceDepth.setTargetValue (sauce01);

    updateReverbSettings (decaySec, smoke01, sizzle01);
    updateSmokeFilters (smoke01);
    updateSizzleFilter (sizzle01);

    sauceChorus.setRate (0.42f + sauce01 * 0.45f);
    sauceChorus.setDepth (0.12f + sauce01 * 0.58f);
    sauceChorus.setCentreDelay (6.8f + sauce01 * 2.5f);
    sauceChorus.setFeedback (0.02f + sauce01 * 0.06f);
}

//==============================================================================
void ThurmanPlateAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                               juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const auto totalNumInputChannels  = getTotalNumInputChannels();
    const auto totalNumOutputChannels = getTotalNumOutputChannels();
    const auto numSamples             = buffer.getNumSamples();
    const auto numChannels            = buffer.getNumChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, numSamples);

    if (numSamples <= 0 || numChannels <= 0)
        return;

    if (dryBuffer.getNumSamples() < numSamples || dryBuffer.getNumChannels() < numChannels)
        dryBuffer.setSize (numChannels, numSamples, false, false, true);
    if (earlyScratch.getNumSamples() < numSamples || earlyScratch.getNumChannels() < numChannels)
        earlyScratch.setSize (numChannels, numSamples, false, false, true);

    updateParametersFromAPVTS();

    for (int ch = 0; ch < numChannels; ++ch)
        dryBuffer.copyFrom (ch, 0, buffer, ch, 0, numSamples);

    juce::dsp::AudioBlock<float> wetBlock (buffer);
    juce::dsp::ProcessContextReplacing<float> ctx (wetBlock);

    {
        smoothPredelaySamples.skip (numSamples);
        preDelay.setDelay (smoothPredelaySamples.getCurrentValue());
        preDelay.process (ctx);
    }

    {
        for (int ch = 0; ch < numChannels; ++ch)
            earlyScratch.copyFrom (ch, 0, buffer, ch, 0, numSamples);

        for (int ch = 0; ch < numChannels; ++ch)
        {
            auto* in  = earlyScratch.getReadPointer (ch);
            auto* out = buffer.getWritePointer (ch);

            for (int i = 0; i < numSamples; ++i)
            {
                const float x = in[i];
                earlyDelay.pushSample (ch, x);

                float er = 0.0f;
                for (int t = 0; t < numEarlyTaps; ++t)
                {
                    const bool lastTap = (t == numEarlyTaps - 1);
                    const float tap = earlyDelay.popSample (ch, earlyTapSamples[static_cast<size_t> (t)], lastTap);

                    const float pan = earlyTapPan[static_cast<size_t> (t)];
                    const float panGain = (numChannels == 1)
                        ? 1.0f
                        : ((ch == 0) ? (0.5f * (1.0f - pan)) : (0.5f * (1.0f + pan)));

                    er += tap * earlyTapGain[static_cast<size_t> (t)] * panGain;
                }

                out[i] = x * (1.0f - earlyMix * 0.35f) + er * earlyMix;
            }
        }
    }

    plateReverb.process (ctx);

    smokeLowMid.process (ctx);
    smokeDrive.process (ctx);
    smokeShaper.process (ctx);
    smokeLowpass.process (ctx);

    {
        smoothSmokeMakeup.skip (numSamples);
        buffer.applyGain (smoothSmokeMakeup.getCurrentValue());
    }

    sizzleShelf.process (ctx);

    {
        float blockPeak = 0.0f;
        for (int ch = 0; ch < numChannels; ++ch)
        {
            const auto* d = buffer.getReadPointer (ch);
            for (int i = 0; i < numSamples; ++i)
                blockPeak = juce::jmax (blockPeak, std::abs (d[i]));
        }

        if (blockPeak > wetEnv)
            wetEnv += envAttackCoef * (blockPeak - wetEnv);
        else
            wetEnv += envReleaseCoef * (blockPeak - wetEnv);

        smoothSauceDepth.skip (numSamples);
        const float sauce01 = smoothSauceDepth.getCurrentValue();

        const float onset = juce::jlimit (0.0f, 1.0f, wetEnv * 2.2f);
        const float tailWeight = 1.0f - onset * 0.85f;
        sauceChorus.setMix (sauce01 * 0.50f * tailWeight);

        sauceChorus.process (ctx);
    }

    smoothMix.skip (numSamples);
    dryWetMixer.setWetMixProportion (smoothMix.getCurrentValue());

    juce::dsp::AudioBlock<float> dryBlock (dryBuffer);
    dryWetMixer.pushDrySamples (dryBlock.getSubBlock (0, static_cast<size_t> (numSamples)));
    dryWetMixer.mixWetSamples (wetBlock.getSubBlock (0, static_cast<size_t> (numSamples)));
}
//==============================================================================
bool ThurmanPlateAudioProcessor::hasEditor() const { return true; }

juce::AudioProcessorEditor* ThurmanPlateAudioProcessor::createEditor()
{
    return new ThurmanPlateAudioProcessorEditor (*this);
}

//==============================================================================
void ThurmanPlateAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("factoryPreset", activePresetIndex, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void ThurmanPlateAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
    {
        if (xml->hasTagName (apvts.state.getType()) || xml->hasTagName ("ThurmanPlateParams"))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            activePresetIndex = static_cast<int> (tree.getProperty ("factoryPreset", -1));
            apvts.replaceState (tree);
        }
    }
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ThurmanPlateAudioProcessor();
}
