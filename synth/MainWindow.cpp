#include "MainWindow.h"
#include <thread>
#include <vector>
#include <bits/algorithmfwd.h>

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include <algorithm>
#include <math.h>

#include "imgui_internal.h"
constexpr float FRAMERATE = 60.0f;
constexpr std::chrono::duration<double, std::milli> TARGET_FRAMETIME(1000.0 / FRAMERATE);
ImFont* largeFont = nullptr;

void MainWindow::init() {
    // Setup SDL
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_Log("Error: SDL_Init(): %s\n", SDL_GetError());
        return;
    }
    // Create window with SDL_Renderer graphics context
    Uint32 window_flags = SDL_WINDOW_HIDDEN;
    window = SDL_CreateWindow("", 1000, 1000, window_flags);
    if (nullptr == window) {
        SDL_Log("Error: SDL_CreateWindow(): %s\n", SDL_GetError());
        return;
    }
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
    if (nullptr == renderer) {
        SDL_Log("Error: SDL_CreateRenderer(): %s\n", SDL_GetError());
        return;
    }
    SDL_SetWindowPosition(
        window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(window);
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void) io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    // Setup DearImGui style
    ImGui::StyleColorsDark();
    ImGui::GetStyle().WindowRounding = 0.0f;

    // Setup Platform/Renderer backends
    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
}

void MainWindow::run(Synth &synth) {
    const auto clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    bool done{false};
    while (!done) {
        auto frameStart = std::chrono::high_resolution_clock::now();

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);
            if (SDL_EVENT_QUIT == event.type)
                done = true;
            if ((SDL_EVENT_WINDOW_CLOSE_REQUESTED == event.type)
                && (SDL_GetWindowID(window) == event.window.windowID))
                done = true;
            if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) {
                bool isPressed = event.type == SDL_EVENT_KEY_DOWN;
                SDL_Keycode key = event.key.key;

                synth.handleKeyInput(key, isPressed);
            }
        }

        // Start the Dear ImGui frame
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        // all the UI code description
        draw(synth);

        // Rendering
        ImGui::Render();
        SDL_SetRenderDrawColorFloat(renderer,
                                    clear_color.x, clear_color.y, clear_color.z, clear_color.w);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);

        // Calculate time spent and sleep if needed
        auto frameEnd = std::chrono::high_resolution_clock::now();
        auto frameDuration = frameEnd - frameStart;
        if (frameDuration < TARGET_FRAMETIME) {
            std::this_thread::sleep_for(TARGET_FRAMETIME - frameDuration);
        }
    }

    // Cleanup
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void MainWindow::draw(Synth &synth) {
    ImGui::SetNextWindowSize(ImVec2(650, 390));
    ImGui::Begin("Synth", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
    static std::vector items = {Waveform::Triangle, Waveform::Saw, Waveform::Noise};
    Envelope *envelope = &synth.getEnvelope();
    LowPassFilter *lowPassFilter = &synth.getLowPassFilter();

    ImGui::BeginGroup();
    static float volume = synth.getVolume();
    volume = std::clamp(volume, 0.0f, 1.0f);
    ImGui::Text("VOLUME");
    ImGui::Dummy(ImVec2(.5f, 0));
    ImGui::SameLine();
    ImGui::PushItemWidth(150);
    if (ImGui::VSliderFloat("##volume_slider",ImVec2(30, 287), &volume, 0.0f, 1.0f,"")) {
        synth.setVolume(volume);
    }
    ImGui::PopItemWidth();
    ImGui::EndGroup();

    ImGui::SameLine();

    ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddLine(
        ImVec2(p.x + 4, p.y),
        ImVec2(p.x + 4, p.y + 310),  // 100 pixels de hauteur ici
        ImGui::GetColorU32(ImGuiCol_Separator)
    );
    ImGui::Dummy(ImVec2(8.0f, 0));

    ImGui::SameLine();

    ImGui::BeginGroup();
    for (int i = 0; i < synth.getOscillators().size(); i++) {
        auto &osc = *synth.getOscillators().at(i);
        std::string oscLabel = "OSC" + std::to_string(i);
        bool osc_enabled = osc.isEnabled();
        Waveform osc_waveform = osc.getWaveform();
        float osc_frequency_offset = osc.getFrequencyOffset();
        osc_frequency_offset = std::clamp(osc_frequency_offset, -5.0f, 5.0f);

        if (ImGui::Checkbox(oscLabel.c_str(), &osc_enabled)) {
            osc.setEnabled(osc_enabled);
            std::cout << "OSC1 ENABLED ? " << osc.isEnabled() << std::endl;
        }
        ImGui::PushItemWidth(325);
        ImGui::Text("WAVEFORM");
        if (ImGui::BeginCombo(("##OSC" + std::to_string(i) + " WAVEFORM").c_str(), toString(osc_waveform))) {
            for (auto &item: items) {
                bool is_selected = (osc.getWaveform() == item);
                if (ImGui::Selectable(toString(item), is_selected)) {
                    osc.setWaveform(item);
                    std::cout << oscLabel + " WAVEFORM selected " << toString(osc.getWaveform()) << std::endl;
                }
                if (is_selected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
        ImGui::PopItemWidth();
        ImGui::PushItemWidth(267);
        ImGui::Text("FREQUENCY OFFSET");
        if (ImGui::SliderFloat(("##" + oscLabel + "_frequency_offset").c_str(),
                               &osc_frequency_offset, -5.0f, 5.0f)) {
            osc.setFrequencyOffset(osc_frequency_offset);
        }
        ImGui::PopItemWidth();
        ImGui::SameLine();
        ImGui::PushItemWidth(50);
        if (ImGui::InputFloat(("##" + oscLabel + " frequency offset").c_str(),
                              &osc_frequency_offset,
                              -5.0f, 5.0f)) {
            osc.setFrequencyOffset(osc_frequency_offset);
        }
        ImGui::PopItemWidth();
    }
    ImGui::EndGroup();

    ImGui::SameLine();

    ImVec2 po = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddLine(
        ImVec2(po.x + 4, po.y),
        ImVec2(po.x + 4, po.y + 310),  // 100 pixels de hauteur ici
        ImGui::GetColorU32(ImGuiCol_Separator)
    );
    ImGui::Dummy(ImVec2(8.0f, 0));

    ImGui::SameLine();

    ImGui::BeginGroup();
    static float attack = 0.0f;
    attack = std::clamp(attack, 0.0f, 1.0f);
    ImGui::Text("ATTACK");
    ImGui::PushItemWidth(150);
    if (ImGui::SliderFloat("##attack_slider", &attack, 0.0f, 1.0f)) {
        envelope->setAttack(attack);
    }
    ImGui::PopItemWidth();
    ImGui::SameLine();
    ImGui::PushItemWidth(50);
    if (ImGui::InputFloat("##Attack", &attack)) {
        envelope->setAttack(attack);
    }
    ImGui::PopItemWidth();

    float spacingSize = 8.0f;
    ImGui::Dummy(ImVec2(0.0f, spacingSize));

    static float release = 0.0f;
    release = std::clamp(release, 0.0f, 2.0f);
    ImGui::Text("RELEASE");
    ImGui::PushItemWidth(150);
    if (ImGui::SliderFloat("##release_slider", &release, 0.0f, 2.0f)) {
        envelope->setRelease(release);
    }
    ImGui::PopItemWidth();
    ImGui::SameLine();
    ImGui::PushItemWidth(50);
    if (ImGui::InputFloat("##Release", &release)) {
        envelope->setRelease(release);
    }
    ImGui::PopItemWidth();

    ImGui::Dummy(ImVec2(0.0f, spacingSize));

    static int filter_cutoff = lowPassFilter->getCutoff();
    filter_cutoff = std::clamp(filter_cutoff, 0, 20000);
    ImGui::Text("FILTER CUTOFF");
    ImGui::PushItemWidth(150);
    if (ImGui::SliderInt("##filter_cutoff_slider", &filter_cutoff, 0, 20000)) {
        lowPassFilter->setCutoff(filter_cutoff);
    }
    ImGui::PopItemWidth();
    ImGui::SameLine();
    ImGui::PushItemWidth(50);
    if (ImGui::InputInt("##Filter cutoff", &filter_cutoff, 0, 0)) {
        lowPassFilter->setCutoff(filter_cutoff);
    }
    ImGui::PopItemWidth();

    ImGui::Dummy(ImVec2(0.0f, spacingSize));

    static float filter_resonance = lowPassFilter->getResonance();
    filter_resonance = std::clamp(filter_resonance, 0.0f, .999f);
    ImGui::Text("FILTER RESONANCE");
    ImGui::PushItemWidth(150);
    if (ImGui::SliderFloat("##filter_resonance_slider", &filter_resonance, 0.0f, .999f)) {
        lowPassFilter->setResonance(filter_resonance);
    }
    ImGui::PopItemWidth();
    ImGui::SameLine();
    ImGui::PushItemWidth(50);
    if (ImGui::InputFloat("##Filter resonance", &filter_resonance)) {
        lowPassFilter->setResonance(filter_resonance);
    }
    ImGui::PopItemWidth();

    ImGui::Dummy(ImVec2(0.0f, spacingSize));

    static float filter_auto_variation_amount = lowPassFilter->getAutoVariationAmount();
    filter_auto_variation_amount = std::clamp(filter_auto_variation_amount, 0.0f, 1.0f);
    ImGui::Text("FILTER AUTO VARIATION AMOUNT");
    ImGui::PushItemWidth(150);
    if (ImGui::SliderFloat("##filter_auto_variation_amount_slider", &filter_auto_variation_amount, 0.0f, 1.0f)) {
        lowPassFilter->setAutoVariationAmount(filter_auto_variation_amount);
    }
    ImGui::PopItemWidth();
    ImGui::SameLine();
    ImGui::PushItemWidth(50);
    if (ImGui::InputFloat("##Filter auto variation amount", &filter_auto_variation_amount)) {
        lowPassFilter->setAutoVariationAmount(filter_auto_variation_amount);
    }
    ImGui::PopItemWidth();

    ImGui::Dummy(ImVec2(0.0f, spacingSize));

    static float filter_auto_variation_frequency = lowPassFilter->getAutoVariationFrequency();
    filter_auto_variation_frequency = std::clamp(filter_auto_variation_frequency, 1.0f, 20.0f);
    ImGui::Text("FILTER AUTO VARIATION FREQUENCY");
    ImGui::PushItemWidth(150);
    if (ImGui::SliderFloat("##filter_auto_variation_frequency_slider", &filter_auto_variation_frequency, 1, 20)) {
        lowPassFilter->setAutoVariationFrequency(filter_auto_variation_frequency);
    }
    ImGui::PopItemWidth();
    ImGui::SameLine();
    ImGui::PushItemWidth(50);
    if (ImGui::InputFloat("##Filter auto variation frequency", &filter_auto_variation_frequency, 0, 0)) {
        lowPassFilter->setAutoVariationFrequency(filter_auto_variation_frequency);
    }
    ImGui::PopItemWidth();
    ImGui::EndGroup();

    ImGui::Separator();
    ImGui::BeginGroup();
    static int octave = synth.getOctave();
    octave = std::clamp(octave, -2, 1);
    ImGui::Text("OCTAVE");
    ImGui::PushItemWidth(100);
    if (ImGui::InputInt("##Octave", &octave, 1)) {
        synth.setOctave(octave);
    }
    ImGui::PopItemWidth();
    ImGui::EndGroup();

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(8.0f, 0));
    ImGui::SameLine();

    ImGui::BeginGroup();
    ImGui::Dummy(ImVec2(0.0f, 4.0f));
    for (int noteIndex = 0; noteIndex < 13; noteIndex++) {
        if (ImGui::Button(std::to_string(noteIndex).c_str(), ImVec2(30.0f,30.0f))) {
        }
        if (ImGui::IsItemActivated()) {
            for (const auto &osc: synth.getOscillators()) {
                osc->setNote(octave, noteIndex);
            }
            envelope->noteOn();
        }
        if (ImGui::IsItemDeactivated()) {
            envelope->noteOff();
        }
        if (noteIndex + 1 < 13) {
            ImGui::SameLine();
        }
    }
    ImGui::EndGroup();
    ImGui::End();
}
