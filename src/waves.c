#include "waves.h"

#include "sdlsynth.h"

float sine_wave(float phase) {
	return (SDL_sinf(phase));
}

float square_wave(float phase) {
	return (phase < SDL_PI_F ? 1 : -1);
}

float sawtooth_wave(float phase) {
	return (phase / SDL_PI_F - 1);
}

float triangle_wave(float phase) {
	return (phase < SDL_PI_F ? (phase / HALFPI_F) - 1 : 3 - (phase / HALFPI_F));
}
