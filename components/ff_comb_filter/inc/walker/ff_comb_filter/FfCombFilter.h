#pragma once

#include "walker/delay_line/DelayLine.h"
#include <vector>

namespace walker::ff_comb_filter
{
class FfCombFilter {
private:
    delay_line::DelayLine   delayLine;
    float                   sampleRate;
    float                   gain;
public:
    void    Init(float _sampleRate, float _maxDelaySeconds);
    void    SetDelay(float _delaySeconds);
    void    SetGain(float _gain);
    float   Process(float in);
    void    ProcessBlock(float* data, int numSamples);
};
}
