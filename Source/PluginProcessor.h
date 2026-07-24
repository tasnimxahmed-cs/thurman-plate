#pragma once

#include <JuceHeader.h>
#include "ThurmanBrand.h"

//==============================================================================
/**
    Thurman Plate - BBQ-inspired character plate reverb.

    Signal path (wet):
      Predelay > Early Reflections (metallic plate attack)
      > Plate reverb (damping linked to Smoke / Sizzle)
      > Smoke (low-mid bump + tanh char)
      > Sizzle (high shelf)
      > Sauce (chorus weighted toward the tail via envelope)
      > Dry/Wet mix
*/
class ThurmanPlateAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    ThurmanPlateAudioProcessor();
    ~ThurmanPlateAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    juce::AudioProcessorValueTreeState& getAPVTS() noexcept { return apvts; }

    static constexpr const char* PREDELAY_ID = "predelay";
    static constexpr const char* DECAY_ID    = "decay";
    static constexpr const char* SMOKE_ID    = "smoke";
    static constexpr const char* SIZZLE_ID   = "sizzle";
    static constexpr const char* SAUCE_ID    = "sauce";
    static constexpr const char* MIX_ID      = "mix";

    //==============================================================================
    struct FactoryPreset
    {
        const char* name;
        float predelayMs;
        float decaySec;
        float smoke;
        float sizzle;
        float sauce;
        float mix;
    };

    static int getNumFactoryPresets() noexcept;
    static const FactoryPreset& getFactoryPreset (int index) noexcept;
    void applyFactoryPreset (int index);
    void markPresetCustom() noexcept { activePresetIndex = -1; }
    bool isRecallingPreset() const noexcept { return recallingPreset; }
    int getActiveFactoryPresetIndex() const noexcept { return activePresetIndex; }

private:
    //==============================================================================
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    void updateParametersFromAPVTS();
    void updateReverbSettings (float decaySeconds, float smoke01, float sizzle01);
    void updateSmokeFilters (float smoke01);
    void updateSizzleFilter (float sizzle01);
    void setParameterValue (const juce::String& paramId, float value);
    void rebuildEarlyTapSamples();

    //==============================================================================
    juce::AudioProcessorValueTreeState apvts;

    std::atomic<float>* predelayParam = nullptr;
    std::atomic<float>* decayParam    = nullptr;
    std::atomic<float>* smokeParam    = nullptr;
    std::atomic<float>* sizzleParam   = nullptr;
    std::atomic<float>* sauceParam    = nullptr;
    std::atomic<float>* mixParam      = nullptr;

    //==============================================================================
    using StereoIIR = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>,
                                                     juce::dsp::IIR::Coefficients<float>>;

    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> preDelay { 9600 };

    /** Sparse metallic early reflections - the "plate slap" before the wash. */
    static constexpr int numEarlyTaps = 6;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Linear> earlyDelay { 19200 };
    std::array<float, numEarlyTaps> earlyTapMs   { { 7.3f, 11.1f, 16.7f, 23.9f, 31.2f, 42.5f } };
    std::array<float, numEarlyTaps> earlyTapGain { { 0.55f, 0.42f, 0.33f, 0.25f, 0.18f, 0.12f } };
    std::array<float, numEarlyTaps> earlyTapPan  { { -0.7f, 0.65f, -0.45f, 0.55f, -0.3f, 0.4f } }; // -1..+1
    std::array<float, numEarlyTaps> earlyTapSamples {};
    float earlyMix = 0.35f;

    juce::dsp::Reverb            plateReverb;
    juce::dsp::Gain<float>       smokeDrive;
    StereoIIR                    smokeLowMid;
    juce::dsp::WaveShaper<float> smokeShaper;
    StereoIIR                    smokeLowpass;   // "pit" darkness after saturation
    StereoIIR                    sizzleShelf;
    juce::dsp::Chorus<float>     sauceChorus;
    juce::dsp::DryWetMixer<float> dryWetMixer;

    juce::AudioBuffer<float> dryBuffer;
    juce::AudioBuffer<float> earlyScratch;

    // Smoothed control targets (audio-thread safe once set from atomics).
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothPredelaySamples;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothMix;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothSauceDepth;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothSmokeMakeup;

    // Tail-weighted sauce: fast attack / slow release envelope of wet energy.
    float wetEnv = 0.0f;
    float envAttackCoef  = 0.0f;
    float envReleaseCoef = 0.0f;

    double currentSampleRate = 44100.0;
    int    currentBlockSize  = 512;
    int    activePresetIndex = -1; // -1 = custom / not a factory preset
    bool   recallingPreset   = false;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ThurmanPlateAudioProcessor)
};
