//
// Created by elmos on 15-07-25.
//
#pragma once

enum class Waveform {
  Triangle,
  Saw,
  Noise,
};

// Convertit une forme d’onde en nom lisible
inline const char* toString(Waveform wf) {
  switch (wf) {
    case Waveform::Triangle: return "Triangle";
    case Waveform::Saw:      return "Saw";
    case Waveform::Noise:    return "Noise";
    default:                 return "Unknown";
  }
}

