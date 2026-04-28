#include <raylib.h>
#include "game/shared.h"
#include "game/screens.h"
#include "game/prologue.h"
#include "game/locale.h"

static Music music_intro = { 0 };
static float animation_time = 0.0f;
static Texture2D background = { 0 };
static float background_offset_y = 0.0f;
static float skip = false;
static float skip_time = 2.0f;

void prologue_init()
{
	animation_time = 0.0f;
	background_offset_y = 0;
	skip = false;

	background = LoadTexture("assets/prologue.png");
	if (IsTextureValid(background)) {
		background_offset_y = background.height - screen_height;
	}

	music_intro = LoadMusicStream("assets/audio/distortion_prototype_centurion_of_war.ogg");
	PlayMusicStream(music_intro);
}

void prologue_cleanup()
{
	UnloadMusicStream(music_intro);
	UnloadTexture(background);
}

void prologue_update()
{
	UpdateMusicStream(music_intro);
	SetMusicVolume(music_intro, 1 - transition_time);

	if (game_state == PAUSED) return;

	if (game_state == PLAY) {
		if (IsKeyPressed(KEY_SPACE)) {
			if (skip > 0.0f) {
				set_next_screen(GAMEPLAY);
				TraceLog(LOG_INFO, "set next screen");
				skip = 0.0f;
			} else {
				skip = skip_time;
			}
		}
		if (skip > 0.0f) {
			skip -= GetFrameTime();
			if (skip < 0.0f) skip = 0.0f;
		}

		if (IsKeyDown(KEY_ENTER)) {
			animation_time += GetFrameTime() / 10;
		} else {
			animation_time += GetFrameTime() / 45;
		}

		if (animation_time >= 1.0f) {
			set_next_screen(GAMEPLAY);
			TraceLog(LOG_INFO, "set next screen");
		}
	}
}

void prologue_render()
{
	ClearBackground(BLACK);

	if (IsTextureValid(background)) {
		DrawTexture(background, 0, -background_offset_y + background_offset_y * animation_time, WHITE);
	}

	for (int i = 0; i < STRING_PROLOGUE_COUNT; i++) {
		Vector2 text_pos = {
			screen_width * 0.5f - MeasureTextEx(shared_font, string_prologue[game_language][i], shared_font_size, 1.0f).x * 0.5f,
			screen_height + (shared_font_size * 1.5f) * i - (STRING_PROLOGUE_COUNT * (shared_font_size * 1.5f) + screen_height) * animation_time
		};
		DrawTextEx(
			shared_font, string_prologue[game_language][i],
			(Vector2){ (int)text_pos.x, (int)text_pos.y + 1 },
			shared_font_size, 1.0f, (Color){ 0, 0, 0, 127 }
		);
		DrawTextEx(
			shared_font, string_prologue[game_language][i],
			(Vector2){ (int)text_pos.x, (int)text_pos.y },
			shared_font_size, 1.0f, WHITE
		);
	}

	if (skip) {
		Color white = { 0xff, 0xff, 0xff, 255 * MIN(1, skip / (skip_time * 0.5f)) };
		Color black = { 0x00, 0x00, 0x00, 255 * MIN(1, skip / (skip_time * 0.5f)) };
		DrawTextEx(shared_font, string_skip_prologue[game_language], (Vector2){ 16.0f, 10.0f + 1 }, shared_font_size, 1.0f, black);
		DrawTextEx(shared_font, string_skip_prologue[game_language], (Vector2){ 16.0f, 10.0f }, shared_font_size, 1.0f, white);
	}
}
