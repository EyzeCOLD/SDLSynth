#ifndef KEYS_H
#define KEYS_H
#include <SDL3/SDL.h>

#define KEYS_AMOUNT 13
#define KEY_WIDTH 80
#define KEY_HEIGHT 300
#define KEY_BORDER 10

enum notes { C, Db, D, Eb, E, F, Gb, G, A, Ab, B, Bb, C2 };

typedef struct s_key {
		SDL_FRect	 rect;
		SDL_Scancode scancode;
		const char	*label;
} t_key;

void init_keys(t_key *keys);

#endif
