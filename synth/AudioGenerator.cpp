#include <iostream>
#include "AudioGenerator.h"

#include <memory>
#include <vector>

#include "Oscillator.h"
#include "Synth.h"

constexpr int FRAMES_PER_BUFFER {256};
constexpr int SAMPLE_RATE {44100};

void AudioGenerator::init(void* userData) {

    PaError errorInit = Pa_Initialize();
    if( errorInit != paNoError ) {
        std::cerr << "PortAudio error in Pa_Initialize(): "
                  << Pa_GetErrorText( errorInit ) << std::endl;
        return;
    }

    PaError errorStream;
    PaStream *stream;

    errorStream = Pa_OpenDefaultStream(&stream,
                                       0,
                                       2,
                                       paFloat32,
                                       SAMPLE_RATE,
                                       FRAMES_PER_BUFFER,
                                       audioCallback,
                                       userData );

    errorStream = Pa_StartStream( stream );
    if( errorStream != paNoError ) {
        std::cerr << "PortAudio error in Pa_StartStream(): "
                  << Pa_GetErrorText( errorStream ) << std::endl;
    }
}

int AudioGenerator::audioCallback(const void *inputBuffer,
                                  void *outputBuffer,
                                  unsigned long framesPerBuffer,
                                  const PaStreamCallbackTimeInfo *timeInfo,
                                  PaStreamCallbackFlags statusFlags,
                                  void *userData) {

    auto*synth = static_cast<Synth*>(userData);
    auto* out = static_cast<float*>(outputBuffer);

    for (unsigned long i = 0; i < framesPerBuffer; ++i) {
        float mixedSample = synth->generateSample();

        // Optionnel : normaliser pour éviter saturation
        mixedSample /= static_cast<float>(synth->getOscNum());

        // Stéréo : même signal dans les deux canaux
        out[i * 2] = mixedSample;       // Left
        out[i * 2 + 1] = mixedSample;
    }

    return 0;
}

