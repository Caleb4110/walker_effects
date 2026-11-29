#include "PluginProcessor.h"
#include "juce_audio_processors_headless/juce_audio_processors_headless.h"
#include "juce_core/juce_core.h"
#include "juce_dsp/juce_dsp.h"

ReverbProcessor::ReverbProcessor()
    : AudioProcessor (BusesProperties()
          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createParameters())
{
    size   = apvts.getRawParameterValue("size");
    mix             = apvts.getRawParameterValue("mix");
}

juce::AudioProcessorValueTreeState::ParameterLayout ReverbProcessor::createParameters()
{
    juce::NormalisableRange<float> sizeRange (0.01f, 1.f, 0.f);

    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "size", 1 }, "size",
        sizeRange, 1.f));

    layout.add(std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mix", 1 }, "Mix",
        juce::NormalisableRange<float> (0.f, 1.f, 0.f), 0.5f));

    return layout;
}

bool ReverbProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet()  == layouts.getMainOutputChannelSet();
}

void ReverbProcessor::prepareToPlay (double newSampleRate, int samplesPerBlock)
{
    // Initialse L & R delay lines
    for (size_t i = 0; i < delayLines.size(); i++)
    {
        for (size_t j = 0; j < delayLines[i].size(); j++)
        {
            auto& dl = delayLines[i][j];
            dl.Init (newSampleRate, 1.0f);
            if (j == 0)
            {
                dl.SetDelay((50.f / 1000.f) * newSampleRate); // 50ms to seconds * sr
            }
            else if (j == 1)
            {
                dl.SetDelay((30.9f / 1000.f) * newSampleRate); // 30.9ms to seconds * sr
            }
            else
            {
                throw std::invalid_argument("delay lines added; add other fixed delay times");
            }
        }
    }
    

    // Reset smoothed values and set ramp time (s)
    sMix            .reset (newSampleRate, 0.05);

    // Set the smoothed value's targets
    sMix            .setCurrentAndTargetValue (mix->load());
}

void ReverbProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    // Update target values
    sMix            .setTargetValue(mix->load());

    const int numSamples    = (int) buffer.getNumSamples();
    const int numChannels   = (int) buffer.getNumChannels();

    for (int i = 0; i < numSamples; ++i)
    {
        // Get the next smoothed value per-sample
        const float rawMix     = sMix           .getNextValue();

        for (int ch = 0; ch < numChannels; ++ch)
        {
            float* data = buffer.getWritePointer(ch);
            const float dry = data[i];
            float wet = 0.f;
            auto& delayLinesChannel = delayLines[ch];
            for (auto &dl : delayLinesChannel)
            {
                wet += dl.Process(dry);
            }

            data[i] = (dry * (1.f - rawMix)) + (wet * rawMix);
        }
    }
}

juce::AudioProcessorEditor* ReverbProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new ReverbProcessor(); }
