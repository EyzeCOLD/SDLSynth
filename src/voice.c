#include "voice.h"

#include "sdlsynth.h"

void add_voice(t_voice *voices, unsigned int trig, float freq,
			   float (*wave_func)(float)) {
	for (int i = 0; i < MAX_VOICES; i++) {
		if (voices[i].freq == 0) {
			voices[i].active = true;
			voices[i].freq = freq;
			voices[i].level = 0;
			voices[i].phase = 0;
			voices[i].triggering_key = trig;
			voices[i].wave_func = wave_func;
			return;
		} else if (voices[i].triggering_key == trig) {
			voices[i].active = true;
			return;
		}
	}
}

void deactivate_voice(t_voice *voices, unsigned int trig) {
	for (int i = 0; i < MAX_VOICES; i++) {
		if (voices[i].triggering_key == trig) {
			voices[i].active = false;
		}
	}
}

void remove_voice(t_voice *voices, unsigned int trig) {
	for (int i = 0; i < MAX_VOICES; i++) {
		if (voices[i].triggering_key == trig) {
			voices[i].freq = 0;
			voices[i].level = 0;
			voices[i].phase = 0;
			voices[i].triggering_key = 0;
			voices[i].wave_func = NULL;
		}
	}
}
