//
// Created by elmos on 24-07-25.
//

#include "LowPassFilter.h"

#include <algorithm>
#include <iostream>

LowPassFilter::LowPassFilter(const float sampleRate): sampleRate(sampleRate),
                                                      deltaTime(1 / sampleRate){
};

void LowPassFilter::setCutoff(int value) {
    cutoff = value;
    updateModulatedCutoff();
}

void LowPassFilter::setResonance(float value) {
    resonance = value;
    q = 0.5f / (1.0f - resonance);
    alpha = std::sin(omega) / (2.0f * q);
    updateParams();
}

void LowPassFilter::updateParams() {
    norm = 1.0f / (1.0f + alpha);
    a0 = (1.0f - cosw) * 0.5f * norm;
    a1 = (1.0f - cosw) * norm;
    a2 = (1.0f - cosw) * 0.5f * norm;
    b1 = -2.0f * cosw * norm;
    b2 = (1.0f - alpha) * norm;
}

float LowPassFilter::process(float input) {
    float output = a0 * input + a1 * x1 + a2 * x2 - b1 * y1 - b2 * y2;
    x2 = x1;
    y2 = y1;
    x1 = input;
    y1 = output;
    return output;
}

int LowPassFilter::getCutoff() const {
    return cutoff;
}
float LowPassFilter::getResonance() const {
    return resonance;
}
void LowPassFilter::updateModulatedCutoff() {
    if (autoVariationAmount == 0.0f) {
        modulatedCutoff = cutoff;
    } else {
        modulationPhase += autoVariationFrequency * deltaTime;
        if (modulationPhase >= 1.0f) modulationPhase -= 1.0f;

        // Crée l'oscillation sinusoïdale entre -5000 et +5000 Hz
        float modulation = std::sin(2.0f * std::numbers::pi * modulationPhase);
        // std::cout << "modulated cutoff " + std::to_string(modulatedCutoff) + "\n";
        float deltaCutoff = 5000.0f * autoVariationAmount * modulation;
        modulatedCutoff = static_cast<int>(cutoff + deltaCutoff);
        // Clamp pour éviter des fréquences négatives ou trop hautes
        modulatedCutoff = std::clamp(modulatedCutoff, 20, static_cast<int>(sampleRate) / 2 - 1);
    }
    // Avance la phase de modulation
    updateCutoffParams();
    updateParams();
}
void LowPassFilter::setAutoVariationAmount(float value) {
    autoVariationAmount = value;
}
void LowPassFilter::setAutoVariationFrequency(float value) {
    autoVariationFrequency = value;
}
float LowPassFilter::getAutoVariationAmount() const {
    return autoVariationAmount;
}
float LowPassFilter::getAutoVariationFrequency() const {
    return autoVariationFrequency;
}
void LowPassFilter::updateCutoffParams() {
    omega = 2.0f * std::numbers::pi * modulatedCutoff / sampleRate;
    alpha = std::sin(omega) / (2.0f * q);
    cosw = std::cos(omega);
}

