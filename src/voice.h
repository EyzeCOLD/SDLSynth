#ifndef VOICE_H
#define VOICE_H

#include <stdbool.h>

// One voice or note with information about its frequency, phase, the key that
// triggered it and its wave function.
typedef struct s_voice {
		bool		 active;
		float		 freq;
		float		 level;
		float		 phase;
		unsigned int triggering_key;
		float (*wave_func)(float);
} t_voice;

// Add a voice to a voice array. If the voice array already has MAX_VOICES,
// do nothing.
void add_voice(t_voice *voices, unsigned int trig, float freq,
			   float (*wave_func)(float));

// Find all voices triggered by trig and deactivate them
void deactivate_voice(t_voice *voices, unsigned int trig);

// Find all voices triggered by trig and remove them from voice array
void remove_voice(t_voice *voices, unsigned int trig);

#endif
