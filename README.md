# Synth – Audio Synthesizer in C++

> A digital **audio synthesizer** implemented in **C++**, built as part of the 4DEV4D course at **HE2B**.  
> This project demonstrates key concepts in **digital sound synthesis**, **audio processing**, and **software architecture** using **PortAudio** and **Dear ImGui**.

---

## About the Project
The goal of this project is to design and implement a **real-time software synthesizer** based on **subtractive synthesis** principles.  
It combines multiple oscillators, an envelope generator, and a low-pass filter to produce and manipulate audio signals dynamically.

The program provides a simple graphical interface to control the different sound parameters, such as waveform, frequency, filter cutoff, and envelope timing.

---

## Main Features
- **Three oscillators** (triangle, sawtooth, noise) with individual on/off and frequency offset  
- **ADSR envelope** controlling the amplitude of each note  
- **Low-pass filter** with adjustable cutoff frequency and resonance  
- **Automatic filter variation (LFO)** to modulate the cutoff frequency  
- **Global volume control**  
- **Virtual keyboard** for note triggering  
- **Multithreading:** separate audio and GUI threads for real-time sound generation  
- **Modular architecture:** decoupled audio engine and GUI for reusability

---

## Technologies Used
- **Language:** C++23
- **Audio Library:** PortAudio
- **GUI Library:** Dear ImGui
- **Build System:** CMake
- **Development Environment:** CLion
- **Paradigms:** Object-Oriented Programming, Modular Design, Multithreading

---

## Preview

<p align="center">
  <img src="synth-img/interface.png" alt="Synth Interface Preview" width="600"/><br>
  <em>Demonstration of the synth’s real-time controls (attack, release, and filter modulation)</em>
</p>