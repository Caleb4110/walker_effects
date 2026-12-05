#include <walker/fb_comb_filter/FbCombFilter.h>
#include <walker/delay_line/DelayLine.h>
#include <walker/utils/MathUtils.h>
#include <algorithm>

namespace walker::fb_comb_filter
{
void FbCombFilter::Init(float _sampleRate, float _maxDelaySeconds)
{
    sampleRate  = _sampleRate;
    delayLine.Init(_sampleRate, _maxDelaySeconds);

    // Set to 0 in init
    feedback    = 0;
}

void FbCombFilter::SetDelay(float _delaySeconds)
{
    delayLine.SetDelay(_delaySeconds);
}

void FbCombFilter::SetFeedback(float _feedback)
{
    feedback = _feedback;
}

float FbCombFilter::Process(float in)
{
    float   out;
    float   delayed_sample;

    delayed_sample  = delayLine.Process(in);
    out             = in + (feedback * delayed_sample);

    return out;
}

void FbCombFilter::ProcessBlock(float* data, int numSamples)
{
    for (int i = 0; i < numSamples; ++i)
        data[i] = Process(data[i]);
}
}
