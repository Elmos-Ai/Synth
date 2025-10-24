//
// Created by elmos on 24-07-25.
//

#ifndef LOWPASSFILTER_H
#define LOWPASSFILTER_H
#include <cmath>
#include <numbers>


class LowPassFilter {
    int cutoff = 20000;
    int modulatedCutoff;
    float resonance = 0.0f;
    const float sampleRate;
    float q = 0.5f / (1.0f - resonance);
    float omega = 2.0f * std::numbers::pi * cutoff / sampleRate;
    float alpha = std::sin(omega) / (2.0f * q);
    float cosw = std::cos(omega);
    float norm = 1.0f / (1.0f + alpha);

    float a0 = (1.0f - cosw) * 0.5f * norm;
    float a1 = (1.0f - cosw) * norm;
    float a2 = (1.0f - cosw) * 0.5f * norm;
    float b1 = -2.0f * cosw * norm;
    float b2 = (1.0f - alpha) * norm;

    float x1{}, x2{}, y1{}, y2 = 0.0f;

    float autoVariationFrequency = 0.0f; // en Hz
    float autoVariationAmount = 0.0f;    // entre 0.0 et 1.0
    float modulationPhase = 0.0f;
    float deltaTime;

    void updateParams();
    void updateCutoffParams();
    void setModulatedCutoff();

public:
    explicit LowPassFilter(float sampleRate);

    void setCutoff(int value);
    void setResonance(float value);
    void setAutoVariationFrequency(float value);
    void setAutoVariationAmount(float value);
    int getCutoff() const;
    float getResonance() const;
    float getAutoVariationFrequency() const;
    float getAutoVariationAmount() const;
    void updateModulatedCutoff();
    float process(float input);
};


#endif //LOWPASSFILTER_H
