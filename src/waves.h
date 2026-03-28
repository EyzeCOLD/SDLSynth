#ifndef WAVES_H
#define WAVES_H

#include <SDL3/SDL.h>

// translates the given phase (phase * frequency / samplerate) into a sine wave
float sine_wave(float phase);
// translates the given phase (phase * frequency / samplerate) into a square
// wave
float square_wave(float phase);
// translates the given phase (phase * frequency / samplerate) into a sawtooth
// wave
float sawtooth_wave(float phase);
// translates the given phase (phase * frequency / samplerate) into a triangle
// wave
float triangle_wave(float phase);

#endif
