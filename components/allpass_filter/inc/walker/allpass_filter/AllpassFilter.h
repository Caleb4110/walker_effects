#pragma once

#include <vector>

namespace walker::comb_filter
{
class CombFilter {
private:
    std::vector<float>  buffer;
    int                 mask            = 0;    // delayBuffer.size() - 1 (power of two)
    int                 writeIdx        = 0;
    float               delayInSamples  = 0.f;
    float               sampleRate      = 0.f;
    float               feedback        = 0.f;
public:
    void    Init(float _sampleRate, float _feedback, float _maxDelaySeconds);
    void    SetDelay(float _delaySeconds);
    float   Process(float in);
    void    ProcessBlock(float* data, int numSamples);
    float   GetDelayedSample();
};
}
