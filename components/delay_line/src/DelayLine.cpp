#include <walker/delay_line/DelayLine.h>
#include <walker/utils/MathUtils.h>
#include <algorithm>

namespace walker::delay_line
{
void DelayLine::Init(float _sampleRate, float maxDelaySeconds)
{
    sampleRate = _sampleRate;

    int needed = static_cast<int>(maxDelaySeconds * sampleRate); // a little headroom for the 4-point read
    int size = 1;
    while (size < needed) size <<= 1;

    delayBuffer.assign(static_cast<size_t>(size), 0.0f);
    mask = size - 1;
    writeIdx = 0;

    // Set to 0 for init
    delayInSamples = 0.f;
}

void DelayLine::SetDelay(float _delaySeconds)
{
    float delaySamples = _delaySeconds * sampleRate;

    // Hermite reads one sample newer and two older than the base tap,
    // so the delay must stay within [1, mask - 2]
    delayInSamples = std::clamp(delaySamples, 1.0f, static_cast<float>(mask - 2));
}

float DelayLine::Process(float in)
{
    const float out = this->Read();
    this->Write(in);
    return out;
}

void DelayLine::ProcessBlock(float* data, int numSamples)
{
    for (int i = 0; i < numSamples; ++i)
        data[i] = Process(data[i]);
}

float DelayLine::Read()
{
    const int   whole = static_cast<int>(delayInSamples);
    const float t     = delayInSamples - static_cast<float>(whole);

    // Lambda stored at variable 'at'
    // [&] = capture list (allows the lambda to use the a copy of the 
    //                     surrounding function's variables.
    //                     '[]' would not allow to use surrounding
    //                     variables)
    auto at = [&](int offset) -> float
    {
        return delayBuffer[static_cast<size_t>((writeIdx - whole - offset) & mask)];
    };

    return walker::utils::hermite_f(t, at(-1), at(0), at(1), at(2));
}

void DelayLine::Write(float in)
{
    delayBuffer[static_cast<size_t>(writeIdx)] = in;
    writeIdx = (writeIdx + 1) & mask;
}
}
