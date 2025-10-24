//
// Created by elmos on 21-07-25.
//

#include "Envelope.h"

#include <algorithm>

Envelope::Envelope(const float sampleRate):
sampleRate(sampleRate) {}

float Envelope::process() {
    switch (state) {

        case State::Attack:
            value += 1.0f / (attack * sampleRate);

            if (value >= 1.0f) {
                value = 1.0f;
                state = State::Sustain;
            }
        break;

        case State::Sustain:
            break;

        case State::Release:
            value -= 1.0f / (release * sampleRate);
            if (value <= 0.0f) {
                value = 0.0f;
                state = State::Idle;
            }
        break;

        case State::Idle:
            default:
                break;
    }
    return value;
}

void Envelope::noteOn() {
    state = State::Attack;
}

void Envelope::noteOff() {
    state = State::Release;
}

void Envelope::setAttack(float duration) {
    attack = std::max(duration, 0.002f);
}

void Envelope::setRelease(float duration) {
    release = std::max(duration, 0.002f);
}
bool Envelope::isActive() {
    return state == State::Attack || state == State::Sustain;
}



