#include "dialogue.h"
#include "shared.h"
#include <raylib.h>

void (*after_dialogue_callback)() = NULL;

static const char **dialogue_array = NULL;
static int dialogue_count = 0;
static int dialogue_current = 0;
static float dialogue_char_shown = 0.0f;
static char dialogue_string[1024] = { 0 };
static float dialogue_alpha = 0.0f;
static const float dialogue_fade = 6.0f;
static Texture2D portrait_texture = { 0 };

void make_dialogue(const char **dialogue, int dialogue_size, Texture2D portrait)
{
	game_state = DIALOGUE;
	dialogue_array = dialogue;
	dialogue_count = dialogue_size;
	dialogue_current = 0;
	dialogue_char_shown = 0.0f;
	portrait_texture = portrait;
}

void update_dialogue()
{
	// if (IsTextureValid(portrait_texture)) sprite_animate(portrait_texture);

	size_t dialogue_char_count = utf8_string_char_count(dialogue_array[dialogue_current]);
	dialogue_char_shown += 60.0f * GetFrameTime();
	if (dialogue_char_shown > dialogue_char_count) {
		dialogue_char_shown = dialogue_char_count;
	}

	if (IsKeyPressed(KEY_SPACE)) {
		if (dialogue_char_shown < dialogue_char_count) {
			dialogue_char_shown = dialogue_char_count;
		} else {
			dialogue_char_shown = 0.0f;
			dialogue_current++;
			if (dialogue_current >= dialogue_count) {
				dialogue_current = 0;
				// if (portrait_texture != NULL) sprite_set_frame(portrait_texture, 0);
				game_state = PLAY;
				if (after_dialogue_callback != NULL) after_dialogue_callback();
			}
		}
	}

	// TraceLog(LOG_INFO, "%.1f", dialogue_char_shown);
}

void render_dialogue()
{
	if (game_state == DIALOGUE) {
		dialogue_alpha += GetFrameTime() * dialogue_fade;
		if (dialogue_alpha > 1.0f) dialogue_alpha = 1.0f;
	} else {
		dialogue_alpha -= GetFrameTime() * dialogue_fade;
		if (dialogue_alpha < 0.0f) dialogue_alpha = 0.0f;
	}
	if (dialogue_array != NULL) {
		utf8_substring_into_buffer(dialogue_array[dialogue_current], 0, (int)dialogue_char_shown, dialogue_string);
		int offset = 32 * (1.0f - dialogue_alpha);
		DrawRectangle(16, 128 + offset - 2, 288, 2, (Color){ 0x0, 0x0, 0x0, dialogue_alpha * 127 });
		DrawRectangle(16, 128 + offset, 288, 52, (Color){ 0x42, 0x3E, 0x0A, dialogue_alpha * 255 });
		if (IsTextureValid(portrait_texture)) {
			Color white = WHITE;
			white.a = dialogue_alpha * 255;
			DrawTexture(portrait_texture, 16.0f - (96 * 0.5f) * (1.0f - dialogue_alpha), screen_height - 96.0f, white);

			// draw textbox
			DrawTextBoxed(shared_font,
				dialogue_string,
				(Rectangle){ 16 + 96, 128 + 4 + offset, 288 - (96 + 8), 52 - 8 }, shared_font_size, 1.0f, true,
				(Color){ 0, 0, 0, dialogue_alpha * 255 }
			);
		} else {
			DrawTextBoxed(shared_font,
				dialogue_string,
				(Rectangle){ 16 + 8, 128 + 4 + offset, 288 - 16, 52 - 8 }, shared_font_size, 1.0f, true,
				(Color){ 0, 0, 0, dialogue_alpha * 255 }
			);
		}
	}
}
