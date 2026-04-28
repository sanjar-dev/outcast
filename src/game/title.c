#include "game/title.h"
#include <stdlib.h>
#include <stdbool.h>
#include "game/shared.h"
#include "game/screens.h"
#include "game/locale.h"

typedef enum {
	CHOOSE_LANGUAGE,
	MAIN_MENU,
} TitleState;

static Texture2D title = { 0 };
static Texture2D title_white = { 0 };
static Texture2D star = { 0 };
static int choice = 0;
static float animation = 0.0f;
static bool started_game = false;

static TitleState state;

static const char *i_to_string(int i) {
	switch (i) {
	case ENGLISH:
		return "English";
	case RUSSIAN:
		return "Русский";
	default:
		return "bruh";
	}
}

void title_init()
{
	title = LoadTexture("assets/title.png");
	title_white = LoadTexture("assets/title_white.png");
	star = LoadTexture("assets/star.png");
	started_game = 0.0f;
	choice = 0;
	animation = 0.0f;
}

void title_cleanup()
{
	UnloadTexture(star);
	UnloadTexture(title);
	UnloadTexture(title_white);
}

void title_update()
{
	if (state == CHOOSE_LANGUAGE) {
		if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
			state = MAIN_MENU;
			game_language = choice % LANGUAGE_MAX;
			choice = 0;
		}
		if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) choice += 1;
		if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) choice -= 1;
	} else if (state == MAIN_MENU) {
		animation += GetFrameTime() * 0.75f;
		if (animation > 1.0f) animation = 1.0f;
		if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
			if (!started_game) {
				set_next_screen(PROLOGUE);
				started_game = true;
			}
		}
	}
}

void title_render()
{
	ClearBackground(BLACK);
	if (state == CHOOSE_LANGUAGE) {
		DrawTexture(title_white, 0, 0, WHITE);
		for (int i = 0; i < LANGUAGE_MAX; i++) {
			DrawTextEx(
				shared_font,
				i_to_string(i),
				(Vector2){
					(int)(screen_width * 0.5f - MeasureTextEx(shared_font, i_to_string(i), shared_font_size, 1.0f).x * 0.5f),
					(int)(92.0f + (int)(shared_font_size * 1.5f) * i)
				}, shared_font_size, 1.0f, (abs(choice) % LANGUAGE_MAX == i) ? ORANGE : WHITE
			);
		}
	} else if (state == MAIN_MENU) {
		DrawTexture(title_white, 0, 0, WHITE);
		DrawTexture(title, 0, 0, (Color){WHITE.r, WHITE.g, WHITE.b, 255 * animation});
		DrawTextEx(shared_font, string_start_game[game_language], (Vector2){
			(int)(screen_width * 0.5f - MeasureTextEx(shared_font, string_start_game[game_language], shared_font_size, 1.0f).x * 0.5f),
			(int)(120.0f+1)
		}, shared_font_size, 1.0f, (Color){BLACK.r, BLACK.g, BLACK.b, 255 * animation});
		DrawTextEx(shared_font, string_start_game[game_language], (Vector2){
			(int)(screen_width * 0.5f - MeasureTextEx(shared_font, string_start_game[game_language], shared_font_size, 1.0f).x * 0.5f),
			(int)(120.0f)
		}, shared_font_size, 1.0f, (Color){ORANGE.r, ORANGE.g, ORANGE.b, 255 * animation});
	}
}
