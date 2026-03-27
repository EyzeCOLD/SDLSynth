#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
#include <stdio.h>

#define SAMPLERATE 44100

typedef struct s_wave_data {
		float freq;
		float (*wave_func)(float);
} t_wave_data;

static float sine_wave(float phase) {
	return (SDL_sinf(phase));
}

static float square_wave(float phase) {
	return (phase < SDL_PI_F ? 1 : -1);
}

static float sawtooth_wave(float phase) {
	return (phase / SDL_PI_F - 1);
}

static float triangle_wave(float phase) {
	return (phase < SDL_PI_F ? phase / SDL_PI_F - 1 : 1 - phase / SDL_PI_F);
}

void audio_callback(void* userdata, SDL_AudioStream* stream,
					int additional_amount, int total_amount) {
	t_wave_data* wave_data = (t_wave_data*)userdata;
	static float phase = 0.0f;
	static float samples[128];
	const float	 samplerate = (float)SAMPLERATE;

	while (additional_amount > 0) {
		int samples_to_write = SDL_min(additional_amount, sizeof(samples));
		int count = samples_to_write / sizeof(float);

		for (int i = 0; i < count; i++) {
			samples[i] = wave_data->wave_func(phase);
			phase += 2.0f * SDL_PI_F * (wave_data->freq) / samplerate;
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

	SDL_Window* win = SDL_CreateWindow("SDLSynth", 640, 480, 0);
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

	t_wave_data wave_data = {.freq = 0, .wave_func = sine_wave};

	spec.channels = 1;
	spec.format = SDL_AUDIO_F32;
	spec.freq = SAMPLERATE;
	stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec,
									   audio_callback, &wave_data);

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
						if (octave < 0.125)
							octave = 0.125;
						break;
					case SDLK_B:
						octave *= 2;
						if (octave > 8)
							octave = 8;
						break;
					case SDLK_1:
						wave_data.wave_func = sine_wave;
						break;
					case SDLK_2:
						wave_data.wave_func = square_wave;
						break;
					case SDLK_3:
						wave_data.wave_func = sawtooth_wave;
						break;
					case SDLK_4:
						wave_data.wave_func = triangle_wave;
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
					wave_data.freq = 0;
					strcpy(note, "");
				}
			}
		}

		switch (active_key) {
			case SDL_SCANCODE_UNKNOWN:
				break;
			case SDL_SCANCODE_A:
				strcpy(note, "C");
				wave_data.freq = 261.63 * octave;
				break;
			case SDL_SCANCODE_W:
				strcpy(note, "C#/Db");
				wave_data.freq = 277.18 * octave;
				break;
			case SDL_SCANCODE_S:
				strcpy(note, "D");
				wave_data.freq = 293.66 * octave;
				break;
			case SDL_SCANCODE_E:
				strcpy(note, "D#/Eb");
				wave_data.freq = 311.13 * octave;
				break;
			case SDL_SCANCODE_D:
				strcpy(note, "E");
				wave_data.freq = 329.63 * octave;
				break;
			case SDL_SCANCODE_F:
				strcpy(note, "F");
				wave_data.freq = 349.23 * octave;
				break;
			case SDL_SCANCODE_T:
				strcpy(note, "F#/Gb");
				wave_data.freq = 369.99 * octave;
				break;
			case SDL_SCANCODE_G:
				strcpy(note, "G");
				wave_data.freq = 392 * octave;
				break;
			case SDL_SCANCODE_Y:
				strcpy(note, "G#/Ab");
				wave_data.freq = 415.30 * octave;
				break;
			case SDL_SCANCODE_H:
				strcpy(note, "A");
				wave_data.freq = 440 * octave;
				break;
			case SDL_SCANCODE_U:
				strcpy(note, "A#/Bb");
				wave_data.freq = 466.16 * octave;
				break;
			case SDL_SCANCODE_J:
				strcpy(note, "B");
				wave_data.freq = 493.88 * octave;
				break;
			case SDL_SCANCODE_K:
				strcpy(note, "c");
				wave_data.freq = 523.25 * octave;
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
