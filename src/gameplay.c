#include "raylib.h"
#include "stb_ds.h"

#include "gameplay.h"
#include "shared.h"
#include "screens.h"
#include "sprite.h"
#include "tilemap.h"

// static const char *draw_string = "Where I am from, there is a well-known legend that has been handed down from ancient times. It says \"When the chosen boy reaches the point, he will find the light. The passing of time will shatter the nightmare rock and will reveal the path of light.\" You see, it is my opinion that you are that boy, Ness.";
static bool is_dialogue = false;
static const char *dialogue[] = {
	"Там, откуда я родом, существует известная легенда, передающаяся из поколения в поколение с древних времен.",
	"Там написано: \"Когда избранный мальчик достигнет этой точки, он найдет свет.",
	"Время разобьет этот кошмарный камень, и откроет путь к свету\".",
	"Видешь ли, я считаю, что ты и есть тот мальчик, Несс."
};
static int dialogue_count = 0;
static int dialogue_current = 0;
static float dialogue_char_shown = 0.0f;

static Texture2D dialogue_npatch;
static Texture2D portrait_texturesheet;
static Animation portrait_animation = { 0 };
static Sprite portrait_sprite = { 0 };

static char dialogue_string[1024] = { 0 };

static Player player = { 0 };
static Enemy *enemies = NULL;

static Texture2D tileset;
static Tilemap tilemap;

void gameplay_init()
{
	// load all assets
	dialogue_npatch = LoadTexture("assets/ui.png");
	portrait_texturesheet = LoadTexture("assets/circle.png");
	tileset = LoadTexture("assets/tileset.png");

	if (portrait_texturesheet.width) portrait_animation = create_animation_from_texturesheet(portrait_texturesheet, 64, 64);
	// portrait_sprite = create_sprite(portrait_texturesheet, portrait_frames, (Vector2){ 0.0f, 0.0f }, WHITE, 6);
	portrait_sprite = create_sprite(portrait_animation, (Vector2){ 0.0f, 0.0f, }, WHITE, 6);

	// setup screen
	dialogue_string[0] = '\0';
	dialogue_count = sizeof(dialogue) / sizeof(dialogue[0]);

	player = (Player){
		.rect = (Rectangle){ screen_width * 0.5f - 8.0f, screen_height * 0.5f - 8.0f, 16.0f, 16.0f },
		.lives = 10,
		.speed = 100.0f,
	};

	for (int i = 0; i < 64; i++) {
		Enemy enemy = {
			.dead = false,
			.position = { 16.0f + 48.0f * i, 16.0f },
			.radius = 8.0f,
			.speed = 30.0f,
		};
		arrput(enemies, enemy);
	}

	tilemap = create_tilemap(30, 20, 32, 32, tileset);
	csv_tiles_to_tilemap((int[]){
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,2,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,2,2,2,2,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,2,2,2,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,2,2,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,3,1,1,2,2,2,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,3,3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,3,3,3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,3,3,3,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
		1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	}, 30 * 20, tilemap);
	tilemap.tiles[5] = (Tile){ 0, 1 };
}

void gameplay_cleanup()
{
	destroy_tilemap(&tilemap);

	destroy_animation(portrait_animation);

	// unload assets
	UnloadTexture(tileset);
	UnloadTexture(portrait_texturesheet);
	UnloadTexture(dialogue_npatch);

	arrfree(enemies);
}

void gameplay_update()
{
	Vector2 mouse_pos = get_screen_mouse_pos();

	if (is_dialogue) {
		sprite_animate(&portrait_sprite);

		size_t dialogue_char_count = utf8_string_char_count(dialogue[dialogue_current]);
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
					sprite_set_frame(&portrait_sprite, 0);
					is_dialogue = false;
				}
			}
		}
	} else {
		if (IsKeyPressed(KEY_SPACE)) {
			is_dialogue = true;
		}
	}

	if (player.lives > 0) {
		// move PLAYER with input
		Vector2 input = (Vector2){
			(IsKeyDown(KEY_RIGHT) ? 1 : 0) - (IsKeyDown(KEY_LEFT) ? 1 : 0),
			(IsKeyDown(KEY_DOWN) ? 1 : 0) - (IsKeyDown(KEY_UP) ? 1 : 0)
		};
		input = Vector2Normalize(input);
		player.rect.x += input.x * player.speed * GetFrameTime();
		player.rect.y += input.y * player.speed * GetFrameTime();

		// move ENEMY towards PLAYER
		Vector2 player_pos = { player.rect.x, player.rect.y };
		for (int i = 0; i < arrlenu(enemies); i++) {
			if (!enemies[i].dead) {
				enemies[i].position = Vector2MoveTowards(
					enemies[i].position, player_pos, enemies[i].speed * GetFrameTime()
				);
			}
		}

		// check if ENEMY hurt PLAYER
		for (int i = 0; i < arrlenu(enemies); i++) {
			if (!enemies[i].dead) {
				if (CheckCollisionRecs(player.rect, (Rectangle){
					enemies[i].position.x - enemies[i].radius, enemies[i].position.y - enemies[i].radius,
					enemies[i].radius * 2, enemies[i].radius * 2})) {
					enemies[i].dead = true;
					player.lives -= 1;
				}
			}
		}
	} else if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
		set_next_screen(CREDITS);
	}
}

void gameplay_render()
{
	Vector2 mouse_pos = get_screen_mouse_pos();

	render_tilemap(&tilemap);

	// draw dead enemies
	for (int i = 0; i < arrlenu(enemies); i++) {
		if (!enemies[i].dead) continue;
		Rectangle screen_hull = { -enemies[i].radius, -enemies[i].radius, 800.0f + enemies[i].radius, 450.0f + enemies[i].radius };
		if (CheckCollisionPointRec(enemies[i].position, screen_hull)) {
			DrawCircleV(enemies[i].position, enemies[i].radius, LIGHTGRAY);
		}
	}

	// draw alive enemies
	for (int i = 0; i < arrlenu(enemies); i++) {
		if (enemies[i].dead) continue;
		Rectangle screen_hull = { -enemies[i].radius, -enemies[i].radius, 800.0f + enemies[i].radius, 450.0f + enemies[i].radius };
		if (CheckCollisionPointRec(enemies[i].position, screen_hull)) {
			DrawCircleV(enemies[i].position, enemies[i].radius, GREEN);
		}
	}

	// draw player
	DrawRectangleRec(player.rect, (player.lives > 0) ? ORANGE : GRAY);

	if (is_dialogue) {
		// draw portrait
		DrawTextureNPatch(dialogue_npatch,
			(NPatchInfo){ (Rectangle){ 0.0f, 0.0f, 24.0f, 24.0f }, 8, 8, 16, 16, NPATCH_NINE_PATCH },
			(Rectangle){ 16, 16, 96, 96 }, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE
		);
		sprite_render(&portrait_sprite, (Vector2){ 32.0f, 32.0f });

		// draw textbox
		DrawTextureNPatch(dialogue_npatch,
			(NPatchInfo){ (Rectangle){ 0.0f, 0.0f, 24.0f, 24.0f }, 8, 8, 16, 16, NPATCH_NINE_PATCH },
			(Rectangle){ 128, 16, 496, 96 }, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE
		);
		utf8_substring_into_buffer(dialogue[dialogue_current], 0, (int)dialogue_char_shown, dialogue_string);
		DrawTextBoxed(shared_font,
			dialogue_string,
			(Rectangle){ 128 + 12, 16 + 12, 496 - 24, 96 - 24 }, shared_font_size, 0.0f, true, BLACK
		);
	}

	// draw mouse rect
	DrawRectangle(mouse_pos.x, mouse_pos.y, 16, 16, (Color){ 127, 127, 127, 127 });
}
