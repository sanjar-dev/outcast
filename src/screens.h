#pragma once

typedef enum {
	EXIT,
	GAMEPLAY,
	CREDITS,
} GameScreen;

#define START_SCREEN GAMEPLAY

extern GameScreen current_screen;
extern GameScreen next_screen;

extern void set_next_screen(GameScreen screen);
extern void current_screen_init();
extern void current_screen_cleanup();
extern void current_screen_update();
extern void current_screen_render();
