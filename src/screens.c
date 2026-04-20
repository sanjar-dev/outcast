#include <raylib.h>
#include "screens.h"
#include "gameplay.h"
#include "credits.h"
#include "prologue.h"
#include "title.h"
#include "shared.h"

GameScreen current_screen = START_SCREEN;
GameScreen next_screen = START_SCREEN;
GameScreen requested_screen = START_SCREEN;
GameScreen redirect_screen = START_SCREEN;
GameplayMap game_map = INTRO;

float transition_time = 0.0f;

static bool transitioning = false;
static const float transition_fade = 2.0f;

void set_next_screen(GameScreen screen)
{
	game_state = PAUSED;
	transitioning = true;

	if (current_screen == REDIRECT) {
		transition_time = 1.0f;
	} else {
		transition_time = 0.0f;
	}
	requested_screen = screen;
}

void current_screen_init()
{
	switch (current_screen) {
		case GAMEPLAY: gameplay_init(); break;
		case CREDITS: credits_init(); break;
		case REDIRECT: set_next_screen(redirect_screen); break;
		case PROLOGUE: prologue_init(); break;
		case TITLE: title_init(); break;
		default: break;
	}
}

void current_screen_cleanup()
{
	switch (current_screen) {
		case GAMEPLAY: gameplay_cleanup(); break;
		case CREDITS: credits_cleanup(); break;
		case REDIRECT: break;
		case PROLOGUE: prologue_cleanup(); break;
		case TITLE: title_cleanup(); break;
		default: break;
	}
}

void current_screen_update()
{
	switch (current_screen) {
		case GAMEPLAY: gameplay_update(); break;
		case CREDITS: credits_update(); break;
		case REDIRECT: break;
		case PROLOGUE: prologue_update(); break;
		case TITLE: title_update(); break;
		default: TraceLog(LOG_INFO, "UNIMPLEMENTED SCREEN UPDATE!!!"); break;
	}

	if (transitioning) {
		transition_time += GetFrameTime() * transition_fade;
		if (transition_time >= 1.0f) {
			transition_time = 1.0f;
			game_state = PLAY;
			transitioning = false;
			next_screen = requested_screen;
		}
	} else if (!transitioning && transition_time > 0.0f) {
		transition_time -= GetFrameTime() * transition_fade;
		if (transition_time < 0.0f) transition_time = 0.0f;
	}
}

void current_screen_render()
{
	switch (current_screen) {
		case GAMEPLAY: gameplay_render(); break;
		case CREDITS: credits_render(); break;
		case REDIRECT: break;
		case PROLOGUE: prologue_render(); break;
		case TITLE: title_render(); break;
		default: break;
	}
	if (transition_time) {
		DrawRectangle(0, 0, screen_width, screen_height, (Color){ 0, 0, 0, transition_time * 255 });
	}
}
