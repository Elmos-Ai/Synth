//
// Created by elmos on 17-07-25.
//

#include "Synth.h"

#include <functional>

#include "Oscillator.h"
#include "SDL3/SDL_oldnames.h"

Synth::Synth(const int oscNum, const float sampleRate):
sampleRate(sampleRate),
envelope(sampleRate),
oscNum(oscNum),
lowPassFilter(sampleRate){
	for (int i = 0; i < oscNum; i++) {
		oscillators.emplace_back(std::make_unique<Oscillator>(44100.0f));
	}
}

std::vector<std::unique_ptr<Oscillator>>& Synth::getOscillators() {
  return oscillators;
}
float Synth::generateSample() {
	lowPassFilter.updateModulatedCutoff();
	float sample = 0.0f;
	for (const auto& oscillator : oscillators) {
		if (oscillator->isEnabled()) {
			sample+= oscillator->generateSample();
		}
	}

	return lowPassFilter.process(sample) * envelope.process() * volume;
}

Envelope &Synth::getEnvelope(){
	return envelope;
}

int Synth::getOscNum() const {
	return oscNum;
}
LowPassFilter &Synth::getLowPassFilter() {
	return lowPassFilter;
}
void Synth::setVolume(float volume) {
	this->volume = volume;
}
float Synth::getVolume() const {
	return volume;
}
void Synth::setOctave(int octave) {
	this->octave = octave;
}
int Synth::getOctave() const {
	return octave;
}

void Synth::handleKeyInput(SDL_Keycode key, bool isPressed) {
	static std::unordered_map<SDL_Keycode, int> keyToNote = {
		{SDLK_S,  0},   // C
		{SDLK_E,  1},   // C#
		{SDLK_D,  2},   // D
		{SDLK_R,  3},   // D#
		{SDLK_F,  4},   // E
		{SDLK_G,  5},   // F
		{SDLK_Y,  6},   // F#
		{SDLK_H,  7},   // G
		{SDLK_U,  8},   // G#
		{SDLK_J,  9},   // A
		{SDLK_I, 10},   // A#
		{SDLK_K, 11},   // B
		{SDLK_L, 12}    // C (octave supérieur)
	};

	if (keyToNote.contains(key)) {
		int note = keyToNote[key];
		if (isPressed) {
			if (envelope.isActive() && lastNote!= note) {
				envelope.noteOff();
				noteToIgnore = lastNote;
				lastNote = note;
			}
			if (lastNote == -1) {
				lastNote = note;
			}
				for (auto& osc: oscillators) {
					osc->setNote(octave, note);
					envelope.noteOn();
				}// Calcule la fréquence, démarre enveloppe, etc.
		} else{
			if (note == noteToIgnore) {
				return;
			}
			envelope.noteOff();// Arrête enveloppe
		}
	}
}