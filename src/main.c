#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
#include <stdio.h>

#include "keys.h"
#include "sdlsynth.h"
#include "voice.h"
#include "waves.h"

void audio_callback(void *userdata, SDL_AudioStream *stream,
					int additional_amount, int total_amount) {
	t_voice		*voices = (t_voice *)userdata;
	static float phases[MAX_VOICES];
	static float samples[128];
	const float	 samplerate = (float)SAMPLERATE;

	while (additional_amount > 0) {
		int samples_to_write = SDL_min(additional_amount, sizeof(samples));
		int count = samples_to_write / sizeof(float);

		for (int i = 0; i < count; i++) {
			samples[i] = 0;
			for (int v = 0; v < MAX_VOICES; v++) {
				if (!voices[v].freq)
					continue;
				samples[i] += voices[v].wave_func(phases[v]) / MAX_VOICES *
							  voices[v].level;
				if (voices[v].active)
					voices[v].level = SDL_min(voices[v].level + 0.0001f, 1);
				if (!voices[v].active) {
					if (voices[v].level == 0)
						remove_voice(voices, voices[v].triggering_key);
					else
						voices[v].level = SDL_max(voices[v].level - 0.0001f, 0);
				}
				phases[v] += PI2_F * voices[v].freq / samplerate;
				if (phases[v] >= PI2_F)
					phases[v] -= PI2_F;
			}
		}

		SDL_PutAudioStreamData(stream, samples, samples_to_write);
		additional_amount -= samples_to_write;
	}
}

int main(int argc, char **argv) {
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
		fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
		return (1);
	}

	SDL_Window *win = SDL_CreateWindow("SDLSynth", 640, 480, 0);
	if (!win) {
		fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
		SDL_Quit();
		return (1);
	}

	SDL_Renderer *ren = SDL_CreateRenderer(win, NULL);
	if (!ren) {
		fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
		SDL_DestroyWindow(win);
		SDL_Quit();
		return (1);
	}

	t_key keys[KEYS_AMOUNT];
	init_keys(keys);

	SDL_AudioSpec	 spec;
	SDL_AudioStream *stream = NULL;

	static t_voice voices[MAX_VOICES];

	spec.channels = 1;
	spec.format = SDL_AUDIO_F32;
	spec.freq = SAMPLERATE;
	stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec,
									   audio_callback, &voices);

	if (!stream) {
		SDL_Log("Couldn't create audio stream: %s", SDL_GetError());
		SDL_DestroyWindow(win);
		SDL_Quit();
		return (1);
	}

	SDL_ResumeAudioStreamDevice(stream);

	char	  note[6] = "";
	const int octaves[8] = {1, 2, 4, 8, 16, 32, 64, 128};
	int		  current_oct = 4;
	float (*current_wave)(float) = sine_wave;
	SDL_Event e;
	bool	  quit = false;

	while (!quit) {
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_EVENT_QUIT) {
				quit = true;
				break;
			}

			if (e.type == SDL_EVENT_KEY_DOWN) {
				switch (e.key.key) {
					case SDLK_V:
						current_oct -= 1;
						if (current_oct < 1)
							current_oct = 1;
						break;
					case SDLK_B:
						current_oct += 1;
						if (current_oct > 7)
							current_oct = 7;
						break;
					case SDLK_1:
						current_wave = sine_wave;
						break;
					case SDLK_2:
						current_wave = square_wave;
						break;
					case SDLK_3:
						current_wave = sawtooth_wave;
						break;
					case SDLK_4:
						current_wave = triangle_wave;
						break;
					case SDLK_ESCAPE:
						quit = true;
						break;
					default:
						break;
				}
			}

			if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP) {
				if (e.key.repeat)
					continue;
				float freq = 0;
				float oct = octaves[current_oct] / 16.0f;
				switch (e.key.key) {
					case SDLK_A:
						strcpy(note, "C");
						freq = 261.63;
						break;
					case SDLK_W:
						strcpy(note, "C#/Db");
						freq = 277.18;
						break;
					case SDLK_S:
						strcpy(note, "D");
						freq = 293.66;
						break;
					case SDLK_E:
						strcpy(note, "D#/Eb");
						freq = 311.13;
						break;
					case SDLK_D:
						strcpy(note, "E");
						freq = 329.63;
						break;
					case SDLK_F:
						strcpy(note, "F");
						freq = 349.23;
						break;
					case SDLK_T:
						strcpy(note, "F#/Gb");
						freq = 369.99;
						break;
					case SDLK_G:
						strcpy(note, "G");
						freq = 392;
						break;
					case SDLK_Y:
						strcpy(note, "G#/Ab");
						freq = 415.30;
						break;
					case SDLK_H:
						strcpy(note, "A");
						freq = 440;
						break;
					case SDLK_U:
						strcpy(note, "A#/Bb");
						freq = 466.16;
						break;
					case SDLK_J:
						strcpy(note, "B");
						freq = 493.88;
						break;
					case SDLK_K:
						strcpy(note, "c");
						freq = 523.25;
						break;
					default:
						break;
				}

				if (e.type == SDL_EVENT_KEY_DOWN && freq) {
					add_voice(voices, e.key.key, freq * oct, current_wave);
				} else if (freq) {
					deactivate_voice(voices, e.key.key);
				}
			}
		}

		SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
		SDL_RenderClear(ren);

		// white keys
		for (int k = 0; k < KEYS_AMOUNT; ++k) {
			bool pressed = SDL_GetKeyboardState(NULL)[keys[k].scancode];
			if (strlen(keys[k].label) > 1)
				continue;
			if (pressed)
				SDL_SetRenderDrawColor(ren, 191, 239, 191, 255);
			else
				SDL_SetRenderDrawColor(ren, 239, 255, 239, 255);
			SDL_RenderFillRect(ren, &(keys[k].rect));
		}

		// black keys
		for (int k = 1; k < KEYS_AMOUNT - 1; ++k) {
			bool pressed = SDL_GetKeyboardState(NULL)[keys[k].scancode];
			if (strlen(keys[k].label) == 1)
				continue;
			if (pressed)
				SDL_SetRenderDrawColor(ren, 127, 0, 127, 255);
			else
				SDL_SetRenderDrawColor(ren, 63, 0, 63, 255);
			SDL_RenderFillRect(ren, &(keys[k].rect));
		}

		SDL_RenderPresent(ren);
	}

	SDL_DestroyRenderer(ren);
	SDL_DestroyWindow(win);
	SDL_Quit();

	return (0);
}
