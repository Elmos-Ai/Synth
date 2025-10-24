#include "Oscillator.h"
#include "WaveTableManager.h"
#include <cmath>
#include <bits/stl_algo.h>

Oscillator::Oscillator(const float sampleRate):
    sampleRate(sampleRate)
    {
        table = &WaveTableManager::getWaveTables().at(waveform);
        updatePhaseIncrement();
    }

Waveform Oscillator::getWaveform() const {
    std::lock_guard<std::mutex> lock(mtx);
    return waveform;
}

float Oscillator::getNote() const {
    std::lock_guard<std::mutex> lock(mtx);
    return note;
}

float Oscillator::getFrequencyOffset() const {
    std::lock_guard<std::mutex> lock(mtx);
    return frequencyOffset;
}

bool Oscillator::isEnabled() const {
    std::lock_guard<std::mutex> lock(mtx);
    return enabled;
}

void Oscillator::setWaveform(Waveform wf) {
    std::lock_guard<std::mutex> lock(mtx);
    waveform = wf;
    table = &WaveTableManager::getWaveTables().at(waveform);
}

void Oscillator::setNote(int octave, int noteIndex) {
    std::lock_guard<std::mutex> lock(mtx);
    note = 440.0f * std::pow(2.0f, (octave * 12 + noteIndex - 9) / 12.0f);
    updatePhaseIncrement();
}

void Oscillator::setFrequencyOffset(float offset) {
    std::lock_guard<std::mutex> lock(mtx);
    frequencyOffset = offset;
    updatePhaseIncrement();
}

void Oscillator::setEnabled(bool state) {
    std::lock_guard<std::mutex> lock(mtx);
    enabled = state;
}

float Oscillator::generateSample() {
    std::lock_guard<std::mutex> lock(mtx);
    //
    if (waveform == Waveform::Noise) {
        // bruit blanc dans l’intervalle [-0.5, 0.5]
        return (static_cast<float>(rand()) / RAND_MAX - 0.5f);
    }
    int tableSize = static_cast<int>(table->size());

    float index = phase * tableSize;
    int index0 = static_cast<int>(index) % tableSize;
    int index1 = (index0 + 1) % tableSize;
    float frac = index - index0;

    float sample = table->at(index0) * (1.0f - frac) + table->at(index1) * frac;


    phase += phaseIncrement;
    while (phase >= 1.0f) phase -= 1.0f;

    return  sample;
}

void Oscillator::updatePhaseIncrement() {
    freq = note + frequencyOffset;
    phaseIncrement = freq / sampleRate;
}


