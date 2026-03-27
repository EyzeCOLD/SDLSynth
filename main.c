#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
#include <stdio.h>

#define SAMPLERATE 44100

void audio_callback(void* userdata, SDL_AudioStream* stream,
					int additional_amount, int total_amount) {
	float*		 freq = (float*)userdata;
	static float phase = 0.0f;
	static float samples[128];
	const float	 samplerate = (float)SAMPLERATE;

	while (additional_amount > 0) {
		int samples_to_write = SDL_min(additional_amount, sizeof(samples));
		int count = samples_to_write / sizeof(float);

		for (int i = 0; i < count; i++) {
			samples[i] = SDL_sinf(phase);
			phase += 2.0f * SDL_PI_F * (*freq) / samplerate;
			if (phase >= 2.0f * SDL_PI_F)
				phase -= 2.0f * SDL_PI_F;
		}

		SDL_PutAudioStreamData(stream, samples, samples_to_write);
		additional_amount -= samples_to_write;
	}
}

int main(int argc, char** argv) {
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
		fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
		return (1);
	}

	SDL_Window* win = SDL_CreateWindow("SDL3 Project", 640, 480, 0);
	if (!win) {
		fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
		SDL_Quit();
		return (1);
	}

	SDL_Renderer* ren = SDL_CreateRenderer(win, NULL);
	if (!ren) {
		fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
		SDL_DestroyWindow(win);
		SDL_Quit();
		return (1);
	}

	SDL_SetRenderScale(ren, 4, 4);
	SDL_Event e;
	bool	  quit = false;

	SDL_AudioSpec	 spec;
	SDL_AudioStream* stream = NULL;

	float freq = 0;

	spec.channels = 1;
	spec.format = SDL_AUDIO_F32;
	spec.freq = SAMPLERATE;
	stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec,
									   audio_callback, &freq);

	if (!stream) {
		SDL_Log("Couldn't create audio stream: %s", SDL_GetError());
		SDL_DestroyWindow(win);
		SDL_Quit();
		return (1);
	}

	SDL_ResumeAudioStreamDevice(stream);

	char		 note[6] = "";
	float		 octave = 1;
	SDL_Scancode active_key = SDL_SCANCODE_UNKNOWN;

	while (!quit) {
		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_EVENT_QUIT) {
				quit = true;
				break;
			}

			if (e.type == SDL_EVENT_KEY_DOWN) {
				switch (e.key.key) {
					case SDLK_V:
						octave /= 2;
						if (octave < 0.25)
							octave = 0.25;
						break;
					case SDLK_B:
						octave *= 2;
						if (octave > 4)
							octave = 4;
						break;
					case SDLK_ESCAPE:
						quit = true;
						break;
					default:
						active_key = e.key.scancode;
						break;
				}
			} else if (e.type == SDL_EVENT_KEY_UP) {
				if (e.key.repeat)
					continue;

				if (e.key.scancode == active_key) {
					active_key = SDL_SCANCODE_UNKNOWN;
					freq = 0;
					strcpy(note, "");
				}
			}
		}

		switch (active_key) {
			case SDL_SCANCODE_UNKNOWN:
				break;
			case SDL_SCANCODE_A:
				strcpy(note, "C");
				freq = 261.63 * octave;
				break;
			case SDL_SCANCODE_W:
				strcpy(note, "C#/Db");
				freq = 277.18 * octave;
				break;
			case SDL_SCANCODE_S:
				strcpy(note, "D");
				freq = 293.66 * octave;
				break;
			case SDL_SCANCODE_E:
				strcpy(note, "D#/Eb");
				freq = 311.13 * octave;
				break;
			case SDL_SCANCODE_D:
				strcpy(note, "E");
				freq = 329.63 * octave;
				break;
			case SDL_SCANCODE_F:
				strcpy(note, "F");
				freq = 349.23 * octave;
				break;
			case SDL_SCANCODE_T:
				strcpy(note, "F#/Gb");
				freq = 369.99 * octave;
				break;
			case SDL_SCANCODE_G:
				strcpy(note, "G");
				freq = 392 * octave;
				break;
			case SDL_SCANCODE_Y:
				strcpy(note, "G#/Ab");
				freq = 415.30 * octave;
				break;
			case SDL_SCANCODE_H:
				strcpy(note, "A");
				freq = 440 * octave;
				break;
			case SDL_SCANCODE_U:
				strcpy(note, "A#/Bb");
				freq = 466.16 * octave;
				break;
			case SDL_SCANCODE_J:
				strcpy(note, "B");
				freq = 493.88 * octave;
				break;
			case SDL_SCANCODE_K:
				strcpy(note, "c");
				freq = 523.25 * octave;
				break;
			default:
				break;
		}

		SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
		SDL_RenderClear(ren);

		SDL_SetRenderDrawColor(ren, 0, 255, 0, 255);
		SDL_RenderDebugText(ren, 260 / 4.0, 240 / 4.0, note);

		SDL_RenderPresent(ren);
	}

	SDL_DestroyRenderer(ren);
	SDL_DestroyWindow(win);
	SDL_Quit();

	return (0);
}
