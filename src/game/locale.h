#pragma once

#include "game/shared.h"

// strings
extern const char *string_interact[LANGUAGE_MAX];
extern const char *string_skip_prologue[LANGUAGE_MAX];

// dialogue strings
extern const char *string_echo_shard_pick[LANGUAGE_MAX][4];
extern const char *string_got_echo_shard[LANGUAGE_MAX];

extern const char *string_room_depths_2[LANGUAGE_MAX];
extern const char *string_room_depths_1[LANGUAGE_MAX];
extern const char *string_room_surface[LANGUAGE_MAX];

extern const char *string_start_game[LANGUAGE_MAX];
extern const char *string_all_dead[LANGUAGE_MAX][2];
extern const char *string_rose[LANGUAGE_MAX][5];
extern const char *string_attack_tutorial[LANGUAGE_MAX];
extern const char *string_credits[LANGUAGE_MAX][16];

#define STRING_PROLOGUE_COUNT 15
extern const char *string_prologue[LANGUAGE_MAX][15];
