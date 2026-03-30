#include "keys.h"

static void setup_key(t_key *key, float x, SDL_Scancode trig,
					  const char *label) {
	key->rect.h = KEY_HEIGHT - KEY_BORDER;
	if (strlen(label) > 1)
		key->rect.h /= 2;
	key->rect.w = KEY_WIDTH - KEY_BORDER;
	key->rect.x = x;
	key->rect.y = 0;
	key->scancode = trig;
	key->label = label;
}

void init_keys(t_key *keys) {
	setup_key(&keys[C], 0, SDL_SCANCODE_A, "C");
	setup_key(&keys[Db], KEY_WIDTH * 0.5f, SDL_SCANCODE_W, "Db");
	setup_key(&keys[D], KEY_WIDTH, SDL_SCANCODE_S, "D");
	setup_key(&keys[Eb], KEY_WIDTH * 1.5f, SDL_SCANCODE_E, "Eb");
	setup_key(&keys[E], KEY_WIDTH * 2.0f, SDL_SCANCODE_D, "E");
	setup_key(&keys[F], KEY_WIDTH * 3.0f, SDL_SCANCODE_F, "F");
	setup_key(&keys[Gb], KEY_WIDTH * 3.5f, SDL_SCANCODE_T, "Gb");
	setup_key(&keys[G], KEY_WIDTH * 4.0f, SDL_SCANCODE_G, "G");
	setup_key(&keys[Ab], KEY_WIDTH * 4.5f, SDL_SCANCODE_Y, "Ab");
	setup_key(&keys[A], KEY_WIDTH * 5.0f, SDL_SCANCODE_H, "A");
	setup_key(&keys[Bb], KEY_WIDTH * 5.5f, SDL_SCANCODE_U, "Bb");
	setup_key(&keys[B], KEY_WIDTH * 6.0f, SDL_SCANCODE_J, "B");
	setup_key(&keys[C2], KEY_WIDTH * 7.0f, SDL_SCANCODE_K, "c");
}
