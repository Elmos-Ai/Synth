//
// Created by elmos on 18-07-25.
//

#include <cmath>   // pour std::abs, std::fmod
#include <cstdlib> // pour rand()
#include <functional>
#include "WaveTableManager.h"

std::map<Waveform, std::vector<float>> WaveTableManager::waveTables;
std::vector<Waveform> WaveTableManager::waveforms =  {
    Waveform::Triangle,
    Waveform::Saw,
    Waveform::Noise,
};

// Triangle : valeur linéaire en dents de scie symétrique
float WaveTableManager::triangleWave(float phase) {
    float value = 2.0f * std::abs(2.0f * (phase - std::floor(phase + 0.5f))) - 1.0f;
    return value *= 0.5f; // Normalise to [-0.5, 0.5]
}

// Saw (dent de scie) : monte linéairement de -1 à +1
float WaveTableManager::sawWave(float phase) {
    return 2.0f * (phase - std::floor(phase++)) - 1.0f;
}

// Bruit blanc : retourne un float aléatoire entre -1.0 et 1.0
float WaveTableManager::noiseWave(float /* phase */) {
    return 2.0f * (float(rand()) / RAND_MAX) - 1.0f;
}

void WaveTableManager::generateWaveTables() {
    for (auto& wf : waveforms) {
        std::vector<float> table(512);
        std::function<float(float)> waveformFunc;

        switch (wf) {
            case Waveform::Triangle:
              waveformFunc = triangleWave; break;
            case Waveform::Saw:
              waveformFunc = sawWave; break;
            case Waveform::Noise:
              waveformFunc = noiseWave; break;
            default:
                continue;
        }
        for(int i = 0; i < table.size(); i++) {
            table[i] = waveformFunc(float(i) / table.size());
        }
        normalizeWaveTable(table);
        waveTables[wf] = std::move(table);
    }
}

const std::map<Waveform, std::vector<float>>& WaveTableManager::getWaveTables() {
  static bool initialized = false;
  if (!initialized) {
    generateWaveTables();
  }
  return waveTables;
}

void WaveTableManager::normalizeWaveTable(std::vector<float>& table) {
    float maxAmp = 0.0f;
    for (float value : table) {
        if (std::abs(value) > maxAmp) maxAmp = std::abs(value);
    }

    if (maxAmp > 0.0f) {
        float scale = 0.5f / maxAmp;
        for (float& value : table) {
            value *= scale;
        }
    }
}
