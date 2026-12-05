#include <walker/ff_comb_filter/FfCombFilter.h>
#include <walker/delay_line/DelayLine.h>
#include <walker/utils/MathUtils.h>
#include <algorithm>

namespace walker::ff_comb_filter
{
void FfCombFilter::Init(float _sampleRate, float _maxDelaySeconds)
{
    sampleRate  = _sampleRate;
    delayLine.Init(_sampleRate, _maxDelaySeconds);

    // Set to 0 in init
    feedback    = 0;
}

void FfCombFilter::SetDelay(float _delaySeconds)
{
    delayLine.SetDelay(_delaySeconds);
}

void FfCombFilter::SetGain(float _gain)
{
    gain = _gain;
}

float FfCombFilter::Process(float in)
{
    float   out;
    float   delayed_sample;

    delayed_sample  = delayLine.Process(in);
    out             = in + (gain * delayed_sample);

    return out;
}

void FfCombFilter::ProcessBlock(float* data, int numSamples)
{
    for (int i = 0; i < numSamples; ++i)
        data[i] = Process(data[i]);
}
}
