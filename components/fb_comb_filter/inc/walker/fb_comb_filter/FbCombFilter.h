#pragma once

#include "walker/delay_line/DelayLine.h"
#include <vector>

namespace walker::fb_comb_filter
{
class FbCombFilter {
private:
    delay_line::DelayLine   delayLine;
    float                   sampleRate;
    float                   feedback;
public:
    void    Init(float _sampleRate, float _maxDelaySeconds);
    void    SetDelay(float _delaySeconds);
    void    SetFeedback(float _feedback);
    float   Process(float in);
    void    ProcessBlock(float* data, int numSamples);
};
}
