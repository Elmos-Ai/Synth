#pragma once

#include <vector>
#include <mutex>
#include "Waveform.h"

class Oscillator {
public:
    explicit Oscillator(float sampleRate);

    Waveform getWaveform() const;
    float getNote() const;
    float getFrequencyOffset() const;
    bool isEnabled() const;

    void setWaveform(Waveform wf);
    void setNote(int octave, int noteIndex);
    void setFrequencyOffset(float offset);
    void setEnabled(bool enabled);

    float generateSample();

private:
    mutable std::mutex mtx;

    bool enabled = true;

    float sampleRate = 0.0f;
    Waveform waveform = Waveform::Triangle;
    float frequencyOffset = 0.0f;
    float note = 440.0f;
    float freq = 440.0f;
    float phase = 0.0f;
    float phaseIncrement = 0.0f;
    const std::vector<float>* table = nullptr;

    void updatePhaseIncrement();
};
