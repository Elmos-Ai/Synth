#include <iostream>
#include "MainWindow.h"
#include "Oscillator.h"
#include "Synth.h"
#include "AudioGenerator.h"

int main() {
    MainWindow mainWindow;
    Synth synth(3, 44100.0f);
    AudioGenerator audioGenerator;
    audioGenerator.init(&synth);
    mainWindow.init();
    mainWindow.run(synth);

    return 0;
}