#pragma once

#include "sprite.h"

extern void (*after_dialogue_callback)();

// sets the game state to dialogue!
extern void make_dialogue(const char *dialogue[], int dialogue_size, Texture2D portrait);
extern void update_dialogue();
extern void render_dialogue();
