//
// Created by elmos on 21-07-25.
//

#pragma once

class Envelope {
    enum class State{
        Attack,
        Release,
        Sustain,
        Idle,
    };

    State state = State::Idle;
    float attack = 0.002f;
    float release = 0.002f;
    float sampleRate;
    float value = 0.0f;


    public:
        explicit Envelope(float sampleRate);
        void setAttack(float duration);
        void setRelease(float duration);
        void noteOn();
        void noteOff();
        float process();
        bool isActive();
};

