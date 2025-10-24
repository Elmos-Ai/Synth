//
// Created by elmos on 18-07-25.
//
#include <map>
#include <iostream>
#include <vector>
#include "Waveform.h"
#ifndef WAVETABLEMANAGER_H
#define WAVETABLEMANAGER_H




class WaveTableManager {
    static std::map<Waveform, std::vector<float>> waveTables;
    static std::vector<Waveform> waveforms;
    static float triangleWave(float phase);
    static float sawWave(float phase);
    static float noiseWave(float phase);
    static void generateWaveTables();
    static void normalizeWaveTable(std::vector<float>& table);

    public:
      static const std::map<Waveform, std::vector<float>>& getWaveTables();
};



#endif //WAVETABLEMANAGER_H
