#include "screens.h"
#include "gameplay.h"
#include "credits.h"

GameScreen current_screen = START_SCREEN;
GameScreen next_screen = START_SCREEN;

void set_next_screen(GameScreen screen)
{
	next_screen = screen;
}

void current_screen_init()
{
	switch (current_screen) {
		case GAMEPLAY: gameplay_init(); break;
		case CREDITS: credits_init(); break;
		default: break;
	}
}

void current_screen_cleanup()
{
	switch (current_screen) {
		case GAMEPLAY: gameplay_cleanup(); break;
		case CREDITS: credits_cleanup(); break;
		default: break;
	}
}

void current_screen_update()
{
	switch (current_screen) {
		case GAMEPLAY: gameplay_update(); break;
		case CREDITS: credits_update(); break;
		default: break;
	}
}

void current_screen_render()
{
	switch (current_screen) {
		case GAMEPLAY: gameplay_render(); break;
		case CREDITS: credits_render(); break;
		default: break;
	}
}
