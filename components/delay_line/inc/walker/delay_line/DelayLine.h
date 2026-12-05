// DelayLine.h
#pragma once

#include <vector>

namespace walker::delay_line
{
class DelayLine {
private:
    std::vector<float>  delayBuffer;
    int                 mask; // delayBuffer.size() - 1 (power of two)
    int                 writeIdx;
    float               delayInSamples;
    float               sampleRate;
public:
    void    Init(float _sampleRate, float _maxDelaySeconds);
    void    SetDelay(float _delayInSamples);
    float   Process(float in);
    void    ProcessBlock(float* data, int numSamples);
    float   Read();
    void    Write(float in);
};
}
