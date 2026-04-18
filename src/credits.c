#include "credits.h"
#include "shared.h"
#include "screens.h"

static const char *credits[] = {
	"$star",
	"[ СОЗДАТЕЛЬ ]",
	"Solstice Enigma",
	"",
	"$star",
	"[ СОЗДАНО С ПОМОЩЬЮ ]",
	"raylib (@raysan5)",
	"Unifont (GNU)",
	"",
	"$star",
	"[ ОСОБАЯ БЛАГОДАРНОСТЬ ]",
	"@hhmmmguy",
	"@azaman_3000",
	"",
	"$star",
	"Спасибо за игру!",
	"Мне было весело над ней работать.",
	"Создано для GameCon Game Jam 2026.",
};

static int credits_len;
static float credits_scroll;
static Texture2D sample_texture;
static Texture2D star_texture;

static const int credits_gap = 16;
static const float credits_speed = 20.0f;
static const float credits_speed_fast = 100.0f;

static Texture2D get_inline_texture(const char *name)
{
	if (TextIsEqual(name, "star")) return star_texture;
	return sample_texture;
}

void credits_init()
{
	credits_scroll = 0.0f;
	credits_len = sizeof(credits) / sizeof(credits[0]);
	sample_texture = LoadTexture("assets/sample.png");
	star_texture = LoadTexture("assets/star.png");
}

void credits_cleanup()
{
	UnloadTexture(star_texture);
	UnloadTexture(sample_texture);
}

void credits_update()
{
	{
		float scroll_speed = credits_speed;
		if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_SPACE)) scroll_speed = credits_speed_fast;
		credits_scroll += GetFrameTime() * scroll_speed;
	}

	if ((screen_height + (shared_font_size + credits_gap) * (credits_len - 1) - credits_scroll) <= -shared_font_size) {
		if (IsKeyPressed(KEY_ESCAPE)) {
			set_next_screen(EXIT);
		}
	}
}

void credits_render()
{
	for (int i = 0; i < credits_len; i++) {
		if (credits[i][0] == '$') {
			Texture inline_texture = get_inline_texture(&credits[i][1]);
			Vector2 inline_pos = {
				screen_width * 0.5f - inline_texture.width * 0.5f,
				screen_height + (shared_font_size + credits_gap) * i - credits_scroll - (inline_texture.height - shared_font_size) * 0.5f
			};
			DrawTexture(inline_texture, inline_pos.x, inline_pos.y, WHITE);
		} else {
			Vector2 credits_pos = {
				screen_width * 0.5f - MeasureTextEx(shared_font, credits[i], shared_font_size, 1.0f).x * 0.5f,
				screen_height + (shared_font_size + credits_gap) * i - credits_scroll
			};
			DrawTextEx(shared_font, credits[i], (Vector2){ floorf(credits_pos.x), floorf(credits_pos.y) }, shared_font_size, 1.0f, BLACK);
		}
	}
}
