#include <cstdint>
#include <vector>
#include "pulse/pulse.hpp"
#include "triangle/triangle.hpp"
#include "noise/noise.hpp"
#include "dmc/dmc.hpp"
#include "audio_filter/filter.hpp"
#include <SDL2/SDL.h>
#include <atomic>
#include <array>
#include <cstddef>
#include "../../extern/blip_buf/blip_buf.h"

#pragma once
using namespace std;

#include <mutex>

class APU
{
public:
    SDL_AudioDeviceID audioDevice = 0;

    bool initAudio();
    void shutdownAudio();

    static void audioCallback(void *userdata, Uint8 *stream, int len);
    static constexpr size_t RING_SIZE = 8192;
    static constexpr size_t RING_MASK = RING_SIZE - 1;

    std::array<float, RING_SIZE> ring{};
    std::atomic<size_t> readIdx{0};
    std::atomic<size_t> writeIdx{0};

    bool pushSample(float s);
    PulseChannel pulse1;
    PulseChannel pulse2;
    TriangleChannel triangle;
    NoiseChannel noise;
    DMCChannel dmc;
    AudioFilter filter;

    bool apuEnabled = true;
    bool pal = false;

    uint64_t cpuCycles = 0;

    uint32_t frameCounter;

    double sampleRate = 44100;
    double sampleAccumulator = 0;
    double sampleTimer = 0.0;
    double mixedOutput = 0.0f;

    std::vector<float> audioBuffer;

    void write(uint16_t addr, uint8_t value);
    uint8_t read(uint16_t addr);
    void clock();
    double mix();

    void generateSamples();

    bool fiveStepMode = false;
    bool frameIRQ = false;
    bool IRQFire = false;

    bool FCResetPending = false;
    uint8_t FCResetDelay = 0;

    double pulseMixer();
    double tndMixer();

    void clockFrameCounter();
    void clockQuarterFrame();
    void clockHalfFrame();

    size_t fill() const;

    blip_t *blip = nullptr;
    int lastAmp = 0;
    unsigned clockTime = 0;
};