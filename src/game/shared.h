#pragma once

#include <raylib.h>
#include <raymath.h>

#define MAX(x, y) (((x) > (y)) ? (x) : (y))
#define MIN(x, y) (((x) < (y)) ? (x) : (y))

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

// Global variables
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

extern void shared_init();
extern void shared_cleanup();

extern Vector2 get_screen_mouse_pos();
extern int get_screen_mouse_x();
extern int get_screen_mouse_y();

extern void utf8_substring_into_buffer(const char *string, int start_char, int end_char, char *buffer);
extern long utf8_string_char_count(const char *string);

// failed attempt at textbox
extern void draw_text_rect(Rectangle rectangle, const char *text);
extern void draw_rect_border_radius(Rectangle rect, float border_radius, Color color);
// failed attempt at textbox #2
extern void draw_text_box(Rectangle rect, const char *text);

// Additional helper code from official raylib examples
// Draw text using font inside rectangle limits
extern void DrawTextBoxed(Font font, const char *text, Rectangle rec, float fontSize, float spacing, bool wordWrap, Color tint);
// Draw text using font inside rectangle limits with support for text selection
extern void DrawTextBoxedSelectable(Font font, const char *text, Rectangle rec, float fontSize, float spacing, bool wordWrap, Color tint, int selectStart, int selectLength, Color selectTint, Color selectBackTint);
