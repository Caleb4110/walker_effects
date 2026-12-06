#pragma once
#include "juce_audio_basics/juce_audio_basics.h"
#include <array>
#include <atomic>
#include <juce_audio_processors/juce_audio_processors.h>
#include <walker/ff_comb_filter/FfCombFilter.h>
#include <walker/lfo/Lfo.h>

class ChorusProcessor : public juce::AudioProcessor
{
public:
    ChorusProcessor();

    void prepareToPlay (double newSampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override {}
    void setStateInformation (const void*, int) override {}

    juce::AudioProcessorValueTreeState apvts;

private:
    std::vector<std::array<walker::ff_comb_filter::FfCombFilter, 5>>    combFilters; // 5 comb filters for each channel
    std::array<walker::lfo::Lfo, 5>                                     lfos;        // 5 individual lfos for each channel pair of delay lines
    std::array<float, 5>                                                lfoDetunes;  // 5 individual detunes for each lfo

    float sampleRate    = 44100.0f;

    // APVTS values
    std::atomic<float>* baseDelayMs = nullptr;
    std::atomic<float>* lfoDepthMs  = nullptr;
    std::atomic<float>* lfoRateHz   = nullptr;
    std::atomic<float>* rawLayers   = nullptr;
    std::atomic<float>* mix         = nullptr;

    // Smoothed values - These are what we use in code to avoid pops
    //                   and crackles when changing values
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear>           sBaseDelayMs;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear>           sLfoDepthMs;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative>   sLfoRateMs;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear>           sMix;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameters();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChorusProcessor)
};
