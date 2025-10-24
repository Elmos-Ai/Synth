//
// Created by elmos on 17-07-25.
//
#pragma once
#include <iostream>
#include <memory>
#include "Oscillator.h"
#include "Envelope.h"
#include "LowPassFilter.h"
#include "SDL3/SDL_keycode.h"


class Synth {
    const float sampleRate = 0.0f;
    std::vector<std::unique_ptr<Oscillator>> oscillators;
    Envelope envelope;
    LowPassFilter lowPassFilter;
    int oscNum;
    float volume = 1.0f;
    int octave = 0;
    int lastNote = -1;
    int noteToIgnore = -1;
  public:
    Synth(int oscNum, float sampleRate);
    std::vector<std::unique_ptr<Oscillator>>& getOscillators();
    float generateSample();
    Envelope& getEnvelope();
    LowPassFilter& getLowPassFilter();
    [[nodiscard]] int getOscNum() const;
    [[nodiscard]] float getVolume() const;
    void setVolume(float volume);
    void handleKeyInput(SDL_Keycode key, bool isPressed);
    void setOctave(int octave);
    int getOctave() const;
};

