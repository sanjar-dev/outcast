#pragma once

#include <raylib.h>
#include <raymath.h>
#include <stddef.h>

// #define DEBUG_SPRITES

// SHARED TYPES
typedef enum {
	PLAY,
	DIALOGUE,
	PAUSED,
} GameState;

typedef enum {
	ENGLISH,
	RUSSIAN,
	LANGUAGE_MAX
} GameLanguage;

// GLOBAL VARIABLES
extern const int screen_width;
extern const int screen_height;
extern const int window_base_width;
extern const int window_base_height;
extern RenderTexture2D screen_render_target;

extern GameState game_state;
extern GameLanguage game_language;

extern Font shared_font;
extern const float shared_font_size;
extern Texture2D items_texture;

extern Music music_rain;
extern Music floor2_music;
extern Music boss_music;
extern Sound sfx_weapon;
extern Sound sfx_enemy_hit1;
extern Sound sfx_enemy_hit2;
extern Sound sfx_enemy_detect;
extern Sound sfx_hit;

// SHARED FUNCTION CALLS
extern void shared_init();
extern void shared_cleanup();

extern Vector2 get_screen_mouse_pos();
extern int get_screen_mouse_x();
extern int get_screen_mouse_y();

extern void utf8_substring_into_buffer(const char *string, int start_char, int end_char, char *buffer);
extern size_t utf8_string_char_count(const char *string);

extern void draw_text_rect(Rectangle rectangle, const char *text);
extern void draw_rect_border_radius(Rectangle rect, float border_radius, Color color);
extern void draw_text_box(Rectangle rect, const char *text);

// misc util functions from official examples
extern void DrawTextBoxed(Font font, const char *text, Rectangle rec, float fontSize, float spacing, bool wordWrap, Color tint);
extern void DrawTextBoxedSelectable(Font font, const char *text, Rectangle rec, float fontSize, float spacing, bool wordWrap, Color tint, int selectStart, int selectLength, Color selectTint, Color selectBackTint);
