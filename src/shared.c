#include "shared.h"
#include "raylib.h"
#include "utf8.h"

// global variables
const int screen_width = 320;
const int screen_height = 180;
const int window_base_width = 320*3;
const int window_base_height = 180*3;
RenderTexture2D screen_render_target = { 0 };

GameState game_state = PLAY;
GameLanguage game_language = RUSSIAN;

Font shared_font = { 0 };
const float shared_font_size = 10.0f;
Texture2D items_texture = { 0 };

// Music current_music = { 0 };
Music floor2_music = { 0 };
Music boss_music = { 0 };
Music music_rain = { 0 };
Sound sfx_weapon = { 0 };
Sound sfx_enemy_hit1 = { 0 };
Sound sfx_enemy_hit2 = { 0 };
Sound sfx_enemy_detect = { 0 };
Sound sfx_hit = { 0 };

void shared_init()
{
	screen_render_target = LoadRenderTexture(screen_width, screen_height);
	SetTextureFilter(screen_render_target.texture, TEXTURE_FILTER_POINT);

	int codepoints[512] = { 0 };
	for (int i = 0; i < 95; i++) codepoints[i] = 32 + i;
	for (int i = 0; i < 255; i++) codepoints[96 + i] = 0x400 + i;
	shared_font = LoadFontEx("assets/fonts/unifont.otf", shared_font_size, codepoints, 512);

	items_texture = LoadTexture("assets/items.png");

	music_rain = LoadMusicStream("assets/audio/rain_and_thunders_kindland.ogg");
	floor2_music = LoadMusicStream("assets/audio/face_me_solstice.ogg");
	boss_music = LoadMusicStream("assets/audio/sight_solsitce.ogg");
	sfx_weapon = LoadSound("assets/sfx/weapon.wav");
	sfx_enemy_hit1 = LoadSound("assets/sfx/rain_monster1.wav");
	sfx_enemy_hit2 = LoadSound("assets/sfx/rain_monster2.wav");
	sfx_enemy_detect = LoadSound("assets/sfx/detect.wav");
	sfx_hit = LoadSound("assets/sfx/hurt.wav");
	SetSoundVolume(sfx_hit, 2.0f);
}

void shared_cleanup()
{
	UnloadSound(sfx_hit);
	UnloadSound(sfx_enemy_hit2);
	UnloadSound(sfx_enemy_hit1);
	UnloadSound(sfx_weapon);
	UnloadMusicStream(boss_music);
	UnloadMusicStream(music_rain);
	UnloadMusicStream(floor2_music);

	UnloadTexture(items_texture);
	UnloadFont(shared_font);
	UnloadRenderTexture(screen_render_target);
}

Vector2 get_screen_mouse_pos()
{
	Vector2 window_mouse_pos = GetMousePosition();
#ifdef PLATFORM_WEB
	Vector2 window_size = (Vector2){ window_base_width, window_base_height };
#else
	Vector2 window_size = (Vector2){ GetScreenWidth(), GetScreenHeight() };
#endif
	Vector2 mouse_pos_normal = Vector2Divide(window_mouse_pos, window_size);
	return Vector2Multiply(mouse_pos_normal, (Vector2){ screen_width, screen_height });
}

int get_screen_mouse_x()
{
	return get_screen_mouse_pos().x;
}

int get_screen_mouse_y()
{
	return get_screen_mouse_pos().y;
}

void utf8_substring_into_buffer(const char *string, int index, int count, char *buffer)
{
	if (count <= 0) {
		buffer[0] = '\0';
		return;
	}

	utf8_string string_u8 = make_utf8_string(string);
	utf8_char_iter string_iter = make_utf8_char_iter(string_u8);

	int buffer_offset = 0;
	utf8_char current_char;
	int current_char_index = 0;
	while ((current_char = next_utf8_char(&string_iter)).byte_len > 0) {
		if (current_char_index >= index && current_char_index < index + count) {
			const char *current_char_cursor = current_char.str;
			for (char i = 0; i < current_char.byte_len; i++) {
				buffer[buffer_offset] = *current_char_cursor;
				current_char_cursor++;
				buffer_offset += 1;
			}
			buffer[buffer_offset] = '\0';
		}
		current_char_index++;
	}
}

size_t utf8_string_char_count(const char *string)
{
	utf8_string string_u8 = make_utf8_string(string);
	return utf8_char_count(string_u8);
}

// failed attempt at textbox
void draw_text_rect(Rectangle rectangle, const char *text)
{
	// translation-unit wide variables
	static const float spacing = 0.0f;
	static const float leading = 7.0f;
	static const int texbox_margin = 16;

	const char *cursor = text;
	char current_char[2] = { ' ', '\0' };
	float current_char_width = 0.0f;
	float stride_hor = 0.0f;
	float stride_vert = 0.0f;

	while (*cursor != '\0') {
		current_char[0] = *cursor;
		current_char_width = MeasureTextEx(shared_font, current_char, shared_font_size, 0.0f).x;

		if (stride_hor + current_char_width >= rectangle.width - texbox_margin * 2) {
			stride_vert += shared_font_size + leading;
			stride_hor = 0;
		}
		if (stride_vert + 20 >= rectangle.height - texbox_margin * 2) break;

		DrawTextEx(shared_font, current_char,
			(Vector2){rectangle.x + texbox_margin + stride_hor, rectangle.y + texbox_margin + stride_vert},
			shared_font_size, 0.0f, BLACK);

		stride_hor += current_char_width + spacing;
		cursor++;
	}
}

// failed attempt at textbox #2
void draw_text_box(Rectangle rect, const char *text)
{
	// translation-unit wide variables
	static const float spacing = 0.0f;
	static const float leading = 7.0f;
	static const int texbox_margin = 16;

	int text_length = TextLength(text);
	int text_cursor = 0;
	int word_start = 0;
	float word_width = 0.0f;
	float line_width = 0.0f;
	float line_height = 0.0f;

	while (text[text_cursor] != '\0') {
		char current_char[2] = { text[text_cursor], '\0' };
		word_width += MeasureTextEx(shared_font, current_char, shared_font_size, spacing).x + spacing;

		if (text[text_cursor] == ' ' || text_cursor == text_length - 1) {
			if (line_width + word_width > rect.width) {
				line_width = 0;
				line_height += shared_font_size + leading;
			}

			DrawTextEx(
				shared_font,
				TextSubtext(text, word_start, text_cursor - word_start + 1),
				(Vector2){ rect.x + line_width, rect.y + line_height }, shared_font_size, spacing, BLACK
			);

			line_width += word_width;
			word_start = text_cursor + 1;
			word_width = 0.0f;
		}

		text_cursor++;
	}
}

void draw_rect_border_radius(Rectangle rect, float border_radius, Color color)
{
	DrawCircle(rect.x + border_radius, rect.y + border_radius, border_radius, color);
	DrawCircle(rect.x + rect.width - border_radius, rect.y + border_radius, border_radius, color);
	DrawCircle(rect.x + border_radius, rect.y + rect.height - border_radius, border_radius, color);
	DrawCircle(rect.x + rect.width - border_radius, rect.y + rect.height - border_radius, border_radius, color);
	DrawRectangle(rect.x + border_radius, rect.y, rect.width - border_radius * 2, rect.height, color);
	DrawRectangle(rect.x, rect.y + border_radius, rect.width, rect.height - border_radius * 2, color);
}

// Draw text using font inside rectangle limits
void DrawTextBoxed(Font font, const char *text, Rectangle rec, float fontSize, float spacing, bool wordWrap, Color tint)
{
    DrawTextBoxedSelectable(font, text, rec, fontSize, spacing, wordWrap, tint, 0, 0, WHITE, WHITE);
}

// Draw text using font inside rectangle limits with support for text selection
void DrawTextBoxedSelectable(Font font, const char *text, Rectangle rec, float fontSize, float spacing, bool wordWrap, Color tint, int selectStart, int selectLength, Color selectTint, Color selectBackTint)
{
	int length = TextLength(text);  // Total length in bytes of the text, scanned by codepoints in loop

	float textOffsetY = 0;          // Offset between lines (on line break '\n')
	float textOffsetX = 0.0f;       // Offset X to next character to draw

	float scaleFactor = fontSize/(float)font.baseSize;     // Character rectangle scaling factor

	// Word/character wrapping mechanism variables
	enum { MEASURE_STATE = 0, DRAW_STATE = 1 };
	int state = wordWrap? MEASURE_STATE : DRAW_STATE;

	int startLine = -1;         // Index where to begin drawing (where a line begins)
	int endLine = -1;           // Index where to stop drawing (where a line ends)
	int lastk = -1;             // Holds last value of the character position

	for (int i = 0, k = 0; i < length; i++, k++)
	{
		// Get next codepoint from byte string and glyph index in font
		int codepointByteCount = 0;
		int codepoint = GetCodepoint(&text[i], &codepointByteCount);
		int index = GetGlyphIndex(font, codepoint);

		// NOTE: Normally we exit the decoding sequence as soon as a bad byte is found (and return 0x3f)
		// but we need to draw all of the bad bytes using the '?' symbol moving one byte
		if (codepoint == 0x3f) codepointByteCount = 1;
		i += (codepointByteCount - 1);

		float glyphWidth = 0;
		if (codepoint != '\n')
		{
			glyphWidth = (font.glyphs[index].advanceX == 0) ? font.recs[index].width*scaleFactor : font.glyphs[index].advanceX*scaleFactor;

			if (i + 1 < length) glyphWidth = glyphWidth + spacing;
		}

		// NOTE: When wordWrap is ON we first measure how much of the text we can draw before going outside of the rec container
		// We store this info in startLine and endLine, then we change states, draw the text between those two variables
		// and change states again and again recursively until the end of the text (or until we get outside of the container)
		// When wordWrap is OFF we don't need the measure state so we go to the drawing state immediately
		// and begin drawing on the next line before we can get outside the container
		if (state == MEASURE_STATE)
		{
			// TODO: There are multiple types of spaces in UNICODE, maybe it's a good idea to add support for more
			// Ref: http://jkorpela.fi/chars/spaces.html
			if ((codepoint == ' ') || (codepoint == '\t') || (codepoint == '\n')) endLine = i;

			if ((textOffsetX + glyphWidth) > rec.width)
			{
				endLine = (endLine < 1)? i : endLine;
				if (i == endLine) endLine -= codepointByteCount;
				if ((startLine + codepointByteCount) == endLine) endLine = (i - codepointByteCount);

				state = !state;
			}
			else if ((i + 1) == length)
			{
				endLine = i;
				state = !state;
			}
			else if (codepoint == '\n') state = !state;

			if (state == DRAW_STATE)
			{
				textOffsetX = 0;
				i = startLine;
				glyphWidth = 0;

				// Save character position when we switch states
				int tmp = lastk;
				lastk = k - 1;
				k = tmp;
			}
		}
		else
		{
			// float line_height = font.baseSize + (float)font.baseSize/2;
			float line_height = font.baseSize + (float)font.baseSize*0.3;
			if (codepoint == '\n')
			{
				if (!wordWrap)
				{
					textOffsetY += line_height*scaleFactor;
					textOffsetX = 0;
				}
			}
			else
			{
				if (!wordWrap && ((textOffsetX + glyphWidth) > rec.width))
				{
					textOffsetY += line_height*scaleFactor;
					textOffsetX = 0;
				}

				// When text overflows rectangle height limit, just stop drawing
				if ((textOffsetY + font.baseSize*scaleFactor) > rec.height) break;

				// Draw selection background
				bool isGlyphSelected = false;
				if ((selectStart >= 0) && (k >= selectStart) && (k < (selectStart + selectLength)))
				{
					DrawRectangleRec((Rectangle){ rec.x + textOffsetX - 1, rec.y + textOffsetY, glyphWidth, (float)font.baseSize*scaleFactor }, selectBackTint);
					isGlyphSelected = true;
				}

				// Draw current character glyph
				if ((codepoint != ' ') && (codepoint != '\t'))
				{
					DrawTextCodepoint(font, codepoint, (Vector2){ rec.x + textOffsetX, rec.y + textOffsetY }, fontSize, isGlyphSelected? selectTint : tint);
				}
			}

			if (wordWrap && (i == endLine))
			{
				textOffsetY += line_height*scaleFactor;
				textOffsetX = 0;
				startLine = endLine;
				endLine = -1;
				glyphWidth = 0;
				selectStart += lastk - k;
				k = lastk;

				state = !state;
			}
		}

		if ((textOffsetX != 0) || (codepoint != ' ')) textOffsetX += glyphWidth;  // avoid leading spaces
	}
}
