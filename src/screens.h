#pragma once

typedef enum {
	EXIT,
	GAMEPLAY,
	CREDITS,
	REDIRECT,
	PROLOGUE,
	TITLE,
} GameScreen;

typedef enum {
	INTRO = 0,
	FLOOR1 = 1,
	FLOOR2 = 2,
	SURFACE = 3,
} GameplayMap;

#define START_SCREEN TITLE

#define MAX(x, y) (((x) > (y)) ? (x) : (y))
#define MIN(x, y) (((x) < (y)) ? (x) : (y))

extern GameScreen current_screen;
extern GameScreen next_screen;
extern GameScreen redirect_screen;
extern GameplayMap game_map;

extern float transition_time;

extern void set_next_screen(GameScreen wish_screen);
extern void current_screen_init();
extern void current_screen_cleanup();
extern void current_screen_update();
extern void current_screen_render();
