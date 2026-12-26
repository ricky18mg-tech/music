#pragma once
#include <juce_audio_utils/juce_audio_utils.h>

// Audio only: no UI code, no allocation or locks in the callback.
class ToneEngine : public juce::AudioSource
{
public:
    void setPlaying (bool shouldPlay) { playing.store (shouldPlay); }

    void prepareToPlay (int, double sampleRate) override
    {
        phase = 0.0;
        delta = juce::MathConstants<double>::twoPi * 440.0 / sampleRate;
        gain.reset (sampleRate, 0.02);   // 20 ms fade, avoids clicks
    }

    void getNextAudioBlock (const juce::AudioSourceChannelInfo& info) override
    {
        gain.setTargetValue (playing.load() ? 0.2f : 0.0f);

        for (int i = 0; i < info.numSamples; ++i)
        {
            const float s = (float) std::sin (phase) * gain.getNextValue();
            phase += delta;
            if (phase >= juce::MathConstants<double>::twoPi)
                phase -= juce::MathConstants<double>::twoPi;

            for (int ch = 0; ch < info.buffer->getNumChannels(); ++ch)
                info.buffer->setSample (ch, info.startSample + i, s);
        }
    }

    void releaseResources() override {}

private:
    std::atomic<bool> playing { false };
    juce::SmoothedValue<float> gain;
    double phase = 0.0, delta = 0.0;
};
