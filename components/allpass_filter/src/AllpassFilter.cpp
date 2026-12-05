#include <walker/allpass_filter/AllpassFilter.h>
#include <walker/utils/MathUtils.h>
#include <algorithm>

namespace walker::comb_filter
{
void CombFilter::Init(float _sampleRate, float _feedback, float maxDelaySeconds)
{
    sampleRate  = _sampleRate;
    feedback    = _feedback;

    int needed = static_cast<int>(maxDelaySeconds * sampleRate); // a little headroom for the 4-point read
    int size = 1;
    while (size < needed) size <<= 1;

    buffer.assign(static_cast<size_t>(size), 0.0f);
    mask = size - 1;
    writeIdx = 0;
    delayInSamples = 1.0f;
}

void CombFilter::SetDelay(float _delaySeconds)
{
    // Hermite reads one sample newer and two older than the base tap,
    // so the delay must stay within [1, mask - 2]
    float newDelayInSamples = _delaySeconds * sampleRate;
    delayInSamples = std::clamp(newDelayInSamples, 1.0f, static_cast<float>(mask - 2));
}

float CombFilter::Process(float in)
{
    float   out;
    float   delayed_sample;

    delayed_sample = this->GetDelayedSample();

    out             = in + (feedback * delayed_sample);

    buffer[(unsigned int)writeIdx] = out;
    writeIdx = (writeIdx + 1) & mask;

    return out;
}

float CombFilter::GetDelayedSample()
{
    float out;
    float whole;
    float t;

    whole = static_cast<int>(delayInSamples);
    t     = delayInSamples - static_cast<float>(whole);

    // Lambda stored at variable 'at'
    // [&] = capture list (allows the lambda to use the a copy of the 
    //                     surrounding function's variables.
    //                     '[]' would not allow to use surrounding
    //                     variables)
    auto at = [&](int relativeOffset) -> float
    {
        return buffer[static_cast<size_t>((int)(writeIdx - whole - relativeOffset) & mask)];
    };

    out = walker::utils::hermite_f(t, at(-1), at(0), at(1), at(2));

    return out;
}

void CombFilter::ProcessBlock(float* data, int numSamples)
{
    for (int i = 0; i < numSamples; ++i)
        data[i] = Process(data[i]);
}
}
