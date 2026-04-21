#include <raylib.h>
#include <raymath.h>
#include <stdlib.h>
#include "stb_ds.h"
#include "cJSON.h"
#include "dialogue.h"
#include "gameplay.h"
#include "shared.h"
#include "screens.h"
#include "sprite.h"
#include "tilemap.h"
#include "locale.h"
#include "frames.h"

static Camera2D camera = { 0 };
static Vector2 camera_pos = { 0 };
static float camera_shake_x = 0.0f;
static Tilemap tilemap;
static Vector2 tilemap_size;

static const char *room_title = NULL;
static float room_title_alpha = 0.0f;
static float room_timer = 0.0f;
static float rain_volume = 0.0f;

static Texture2D player_texture;
static Texture2D echo_shard_texture;
static Texture2D rose_texture;
static Texture2D weapon_texture;
static Texture2D weapon_effect_texture;
static Texture2D rain_monster_texture;
static Texture2D rain_long_texture;
static Texture2D tileset_texture;
// static Texture2D big_guy_texture;

static Animation player_move_right_anim;
static Animation player_move_left_anim;
static Animation player_move_down_anim;
static Animation player_move_up_anim;
static Animation player_move_ld_anim;
static Animation player_move_rd_anim;
static Animation rain_monster_anim;
static Animation rain_long_anim;
static Animation weapon_effect_anim;

static Player player = { 0 };
static Weapon weapon = { 0 };
static Sprite weapon_effect = { 0 };
static Attack player_attack = { 0 };
static Enemy *enemies = NULL;
static Item *items = NULL;
static Attack *enemy_attacks = NULL;
// static BigGuy big_guy = { 0 };

static bool has_echo_shard = false;
static bool can_show_all_dead_dialogue = false;

static char *map_json_data = NULL;

#define FIXED_ARR_SIZE(arr) sizeof(arr) / sizeof(arr[0])

static void after_echo_shard1()
{
	after_dialogue_callback = NULL;
	make_dialogue(&string_got_echo_shard[game_language], 1, (Texture2D){ 0 });
	has_echo_shard = true;
	for (int i = 0; i < arrlenu(items); i++) {
		if (items[i].type == ECHO_SHARD) {
			arrdel(items, i);
			break;
		}
	}
}

static void item_handle_interact(Item *item)
{
	switch (item->type) {
		case ECHO_SHARD:
			after_dialogue_callback = &after_echo_shard1;
			make_dialogue(string_prologue[game_language], FIXED_ARR_SIZE(string_prologue[game_language]), echo_shard_texture);
			break;
		case GATE:
			if (item->gate_dest == 4) {
				set_next_screen(CREDITS);
			} else {
				game_map = item->gate_dest;
				redirect_screen = GAMEPLAY;
				set_next_screen(REDIRECT);
			}
			break;
		case ROSE:
			make_dialogue(string_rose[game_language], FIXED_ARR_SIZE(string_rose[game_language]), rose_texture);
			break;
		default:
			break;
	}
}

// rat bastard code
static Item *create_items_from_map_json(char *map_json)
{
	Item *items = NULL;

	cJSON *parsed_map_json = cJSON_Parse(map_json);
	const cJSON *layers = cJSON_GetObjectItemCaseSensitive(parsed_map_json, "layers");
	const cJSON *layer = NULL;
	cJSON_ArrayForEach(layer, layers) {
		cJSON *layer_type = cJSON_GetObjectItemCaseSensitive(layer, "type");
		if (cJSON_IsString(layer_type) && TextIsEqual(layer_type->valuestring, "objectgroup")) {
			cJSON *objects = cJSON_GetObjectItemCaseSensitive(layer, "objects");
			cJSON *object = NULL;
			cJSON_ArrayForEach(object, objects) {
				cJSON *object_name = cJSON_GetObjectItemCaseSensitive(object, "name");
				cJSON *object_x = cJSON_GetObjectItemCaseSensitive(object, "x");
				cJSON *object_y = cJSON_GetObjectItemCaseSensitive(object, "y");
				if (cJSON_IsString(object_name) && cJSON_IsNumber(object_x) && cJSON_IsNumber(object_y)) {
					if (TextIsEqual(object_name->valuestring, "player")) {
						// TraceLog(LOG_INFO, "found echo shard");
						player.position.x = object_x->valueint;
						player.position.y = object_y->valueint;
					}
					if (TextIsEqual(object_name->valuestring, "echo_shard")) {
						// TraceLog(LOG_INFO, "found echo shard");
						Item echo_shard = {
							.src_rect = (Rectangle){ 0,0,16,16 },
							.position = (Vector2){ object_x->valueint, object_y->valueint },
							.alpha = 0.0f,
							.type = ECHO_SHARD,
						};
						arrput(items, echo_shard);
					}
					if (TextIsEqual(object_name->valuestring, "rose_npc")) {
						// TraceLog(LOG_INFO, "found echo shard");
						Item rose_npc = {
							.src_rect = (Rectangle){ 48,0,32,32 },
							.position = (Vector2){ object_x->valueint, object_y->valueint },
							.alpha = 0.0f,
							.type = ROSE,
						};
						arrput(items, rose_npc);
					}
					// if (TextIsEqual(object_name->valuestring, "big_guy")) {
					// 	TraceLog(LOG_INFO, "found big guy");
					// 	big_guy.position.x = object_x->valueint;
					// 	big_guy.position.y = object_y->valueint;
					// 	big_guy.lives = 25;
					// 	big_guy.radius = 24;
					// 	big_guy.offset = (Vector2){ 32, 40 };
					// 	big_guy.state = MOVING;
					// 	big_guy.bullets = NULL;
					// }
					if (TextIsEqual(object_name->valuestring, "gate")) {
						// TraceLog(LOG_INFO, "found gate");
						GameplayMap destination = 0;
						cJSON *properties = cJSON_GetObjectItemCaseSensitive(object, "properties");
						cJSON *property = NULL;
						cJSON_ArrayForEach(property, properties) {
							cJSON *property_name = cJSON_GetObjectItemCaseSensitive(property, "name");
							if (cJSON_IsString(property_name) && TextIsEqual(property_name->valuestring, "destination")) {
								cJSON *property_value = cJSON_GetObjectItemCaseSensitive(property, "value");
								if (cJSON_IsNumber(property_value)) destination = property_value->valueint;
							}
						}
						Item gate = {
							.src_rect = (Rectangle){ 16,0,32,64 },
							.position = (Vector2){ object_x->valueint, object_y->valueint },
							.alpha = 0.0f,
							.type = GATE,
							.gate_dest = destination,
						};
						arrput(items, gate);
					}
					if (TextIsEqual(object_name->valuestring, "rain_monster")) {
						// TraceLog(LOG_INFO, "found rain monster");
						Enemy enemy = {
							.dead = false,
							.position = (Vector2){ object_x->valueint, object_y->valueint },
							.radius = 10.0f,
							.speed = 30.0f,
							.sprite = (Sprite){ rain_monster_anim, { 8.0f, 8.0f }, WHITE, 0, 0, 0.0f },
							.lives = 5,
							.search_radius = 100.0f,
						};
						arrput(enemies, enemy);
					}
					if (TextIsEqual(object_name->valuestring, "rain_long")) {
						// TraceLog(LOG_INFO, "found rain monster");
						Enemy enemy = {
							.dead = false,
							.position = (Vector2){ object_x->valueint, object_y->valueint },
							.radius = 10.0f,
							.speed = 30.0f,
							.sprite = (Sprite){ rain_long_anim, { 8.0f, 24.0f }, WHITE, 0, 0, 0.0f },
							.lives = 5,
							.search_radius = 100.0f,
						};
						arrput(enemies, enemy);
					}
				}
			}
		}
	}
	cJSON_Delete(parsed_map_json);

	return items;
}

static Vector2 get_map_json_size(char* map_json) {
	cJSON *parsed_map_json = cJSON_Parse(map_json);
	Vector2 map_size = { 0 };

	const cJSON *width = cJSON_GetObjectItemCaseSensitive(parsed_map_json, "width");
	const cJSON *height = cJSON_GetObjectItemCaseSensitive(parsed_map_json, "height");

	if (cJSON_IsNumber(width) && cJSON_IsNumber(height)) {
		map_size = (Vector2){ (int)width->valueint, (int)height->valueint };
	}

	cJSON_Delete(parsed_map_json);

	return map_size;
};

static void init_specific_map_stuff(GameplayMap map) {
	switch (map) {
		case INTRO:
			tileset_texture = LoadTexture("assets/tiles_intro.png");
			map_json_data = LoadFileText("assets/intro.json");
			rain_volume = 0.05f;
			room_title = "";
			break;
		case FLOOR1:
			tileset_texture = LoadTexture("assets/tiles_soil.png");
			map_json_data = LoadFileText("assets/floor1.json");
			rain_volume = 0.2f;
			room_title = string_room_depths_2[game_language];
			make_dialogue(&string_attack_tutorial[game_language], 1, (Texture2D){ 0 });
			break;
		case FLOOR2:
			tileset_texture = LoadTexture("assets/tiles_soil2.png");
			map_json_data = LoadFileText("assets/floor2.json");
			rain_volume = 0.2f;
			room_title = string_room_depths_1[game_language];
			if (!IsMusicStreamPlaying(floor2_music)) {
				PlayMusicStream(floor2_music);
			}
			break;
		case SURFACE:
			// big_guy_texture = LoadTexture("assets/big_guy.png");
			tileset_texture = LoadTexture("assets/tiles_surface.png");
			map_json_data = LoadFileText("assets/surface.json");
			rain_volume = 0.5f;
			room_title = string_room_surface[game_language];
			if (!IsMusicStreamPlaying(boss_music)) {
				PlayMusicStream(boss_music);
			}
			break;
		default:
			break;
	}
}

void gameplay_init()
{
	if (!IsMusicStreamPlaying(music_rain)) {
		PlayMusicStream(music_rain);
	}

	can_show_all_dead_dialogue = true;

	// load all assets
	echo_shard_texture = LoadTexture("assets/portrait2.png");
	// tileset_texture = LoadTexture("assets/tiles_intro.png");
	player_texture = LoadTexture("assets/player.png");
	weapon_texture = LoadTexture("assets/weapon1.png");
	rain_monster_texture = LoadTexture("assets/rain_monster1.png");
	rain_long_texture = LoadTexture("assets/rain_long.png");
	weapon_effect_texture = LoadTexture("assets/effect1.png");
	rose_texture = LoadTexture("assets/portrait3.png");

	player_move_down_anim = create_animation_from_frames(player_texture, player_move_down_frames, FIXED_ARR_SIZE(player_move_down_frames));
	player_move_right_anim = create_animation_from_frames(player_texture, player_move_right_frames, FIXED_ARR_SIZE(player_move_right_frames));
	player_move_left_anim = create_animation_from_frames(player_texture, player_move_left_frames, FIXED_ARR_SIZE(player_move_left_frames));
	player_move_up_anim = create_animation_from_frames(player_texture, player_move_up_frames, FIXED_ARR_SIZE(player_move_up_frames));
	player_move_ld_anim = create_animation_from_frames(player_texture, player_move_ld_frames, FIXED_ARR_SIZE(player_move_ld_frames));
	player_move_rd_anim = create_animation_from_frames(player_texture, player_move_rd_frames, FIXED_ARR_SIZE(player_move_rd_frames));
	rain_monster_anim = create_animation_from_frames(rain_monster_texture, (Rectangle[]){0.0f, 0.0f, 16.0f, 16.0f}, 1);
	rain_long_anim = create_animation_from_frames(rain_long_texture, (Rectangle[]){0.0f, 0.0f, 16.0f, 32.0f}, 1);
	weapon_effect_anim = create_animation_from_texturesheet(weapon_effect_texture, 32, 32);

	// setup screen
	// player = (Player){
		// .lives = 5,
		// .speed = 100.0f,
		// .sprite = (Sprite){
			// player_move_right_anim,
			// (Vector2){ 16.0f, 31.0f }, WHITE, 6, 0, 0.0f
		// },
		// .position = { 0.0f, 0.0f },
	// };
	player = player_create(0, 0, player_move_right_anim, player_move_left_anim, player_move_down_anim, player_move_up_anim);

	weapon = (Weapon){
		.player = &player,
		.texture = weapon_texture,
		.origin = { 8, 28 },
		.offset = { 0, 0 },
		.rotation = 0.0f,
		.rotation_start = -20.0f,
		.effect = (Sprite){ weapon_effect_anim, { 8, 28 }, WHITE, 24, 0, 0.0f },
	};

	player_attack = (Attack){
		.active = 0.0f,
		.position = Vector2Zero(),
		.radius = 16.0f,
		.enemies_hit = NULL,
		.duration = 0.2f,
	};

	room_title = NULL;
	room_title_alpha = 1.0f;
	room_timer = 3.0f;

	init_specific_map_stuff(game_map);

	if (map_json_data != NULL) {
		tilemap_size = get_map_json_size(map_json_data);
		tilemap = create_tilemap(tilemap_size.x, tilemap_size.y, 16, 16, tileset_texture);
		json_to_tilemap(&tilemap, map_json_data);
		items = create_items_from_map_json(map_json_data);
		UnloadFileText(map_json_data);
	}

	camera = (Camera2D){ (Vector2){ screen_width * 0.5f, screen_height * 0.5f }, Vector2Zero(), 0.0f, 1.0f };
	camera_pos = (Vector2){ player.position.x, player.position.y };
	camera_pos = Vector2Clamp(
		camera_pos,
		(Vector2){ screen_width * 0.5f, screen_height * 0.5f },
		(Vector2){ tilemap.width * tilemap.tile_width - screen_width * 0.5f, tilemap.height * tilemap.tile_height - screen_height * 0.5f }
	);
	camera.target = camera_pos;
}

void gameplay_cleanup()
{
	destroy_tilemap(&tilemap);

	destroy_animation(rain_monster_anim);
	destroy_animation(player_move_down_anim);
	destroy_animation(player_move_up_anim);
	destroy_animation(player_move_right_anim);
	destroy_animation(player_move_left_anim);
	destroy_animation(player_move_ld_anim);
	destroy_animation(player_move_rd_anim);

	// unload assets
	UnloadTexture(rose_texture);
	UnloadTexture(rain_monster_texture);
	UnloadTexture(weapon_texture);
	UnloadTexture(player_texture);
	UnloadTexture(tileset_texture);
	UnloadTexture(echo_shard_texture);

	arrfree(items);
	arrfree(enemies);
}

void gameplay_update()
{
	UpdateMusicStream(music_rain);
	SetMusicVolume(music_rain, (1 - transition_time) * rain_volume);
	if (game_map == FLOOR2) {
		UpdateMusicStream(floor2_music);
		SetMusicVolume(floor2_music, 1.0f - transition_time);
	} else if (game_map == SURFACE) {
		UpdateMusicStream(boss_music);
		SetMusicVolume(boss_music, 1.0f - transition_time);
	}

	room_timer -= GetFrameTime();
	if (room_timer <= 0.0f) {
		room_title_alpha = Lerp(room_title_alpha, 0.0f, 6.0f * GetFrameTime());
	}

	if (game_state == PAUSED) return;

	if (game_state == PLAY) {
		// if (IsKeyPressed(KEY_Z)) {
		// 	set_next_screen(PROLOGUE);
		// }

		if (player.lives > 0) {
			if (arrlenu(enemies) > 0) {
				bool all_dead = true;
				for (int i = 0; i < arrlenu(enemies); i++) {
					if (!enemies[i].dead) all_dead = false;
				}
				// TraceLog(LOG_INFO, "all_dead : %d", all_dead);
				if (all_dead && has_echo_shard && can_show_all_dead_dialogue) {
					make_dialogue(string_all_dead[game_language], FIXED_ARR_SIZE(string_all_dead[game_language]), echo_shard_texture);
					can_show_all_dead_dialogue = false;
				}
			}

			player_update(&player);

			// move PLAYER with input
			// Vector2 input = (Vector2){
				// ((IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) ? 1 : 0) - ((IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) ? 1 : 0),
				// ((IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) ? 1 : 0) - ((IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) ? 1 : 0)
			// };
			// input = Vector2Normalize(input);
			// if (input.x != 0 || input.y != 0) {
				// player.position.x += input.x * player.speed * GetFrameTime();
				// player.position.y += input.y * player.speed * GetFrameTime();
				// player.direction = input;
				// if (input.x != 0) player.sprite.animation = (input.x > 0) ? player_move_right_anim : player_move_left_anim;
				// if (input.y != 0) player.sprite.animation = (input.y > 0) ? player_move_down_anim : player_move_up_anim;
				// if (input.x != 0 && input.y > 0) player.sprite.animation = (input.x > 0) ? player_move_rd_anim : player_move_ld_anim;
				// sprite_animate(&player.sprite);
			// } else {
				// sprite_set_frame(&player.sprite, 0);
			// }
			player.position = Vector2Clamp(player.position, (Vector2){ 0.0f, 0.0f }, (Vector2){ tilemap.width * tilemap.tile_width, tilemap.height * tilemap.tile_height });

			// simulate enemy
			Vector2 player_pos = { player.position.x, player.position.y };
			for (int i = 0; i < arrlenu(enemies); i++) {
				if (!enemies[i].dead) {
					Vector2 enemy_to_player_dir = Vector2Subtract(enemies[i].position, player.position);
					enemy_to_player_dir = Vector2Normalize(enemy_to_player_dir);
					float enemy_distance_to_player = Vector2Length(Vector2Subtract(enemies[i].position, player.position));
					if (enemies[i].state == SEARCH) {
						if (enemy_distance_to_player <= enemies[i].search_radius) {
							enemies[i].state = FOLLOW;
							PlaySound(sfx_enemy_detect);
						}
					} else if (enemies[i].state == FOLLOW) {
						enemies[i].position = Vector2MoveTowards(
							enemies[i].position, player_pos, enemies[i].speed * GetFrameTime()
						);
						if (enemy_distance_to_player <= 42.0f) {
							enemies[i].state = ATTACK;
							enemies[i].enemy_cooldown = 1.0f;
							Attack enemy_attack = {
								(Vector2){ enemies[i].position.x + -enemy_to_player_dir.x * 18, enemies[i].position.y + -enemy_to_player_dir.y * 18 },
								8.0f, NULL, 0.2f, 0.2f, false
							};
							arrput(enemy_attacks, enemy_attack);
						}
					} else if (enemies[i].state == ATTACK) {
						enemies[i].enemy_cooldown -= GetFrameTime();
						if (enemies[i].enemy_cooldown <= 0.0f) {
							enemies[i].state = FOLLOW;
						}
					}
				}
			}

			// hitting with weapon, checking attack
			weapon.rotation = Lerp(weapon.rotation, weapon.rotation_start, 6.0f * GetFrameTime());
			if ((IsKeyPressed(KEY_Z) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) && player_attack.active <= 0.0f) {
				PlaySound(sfx_weapon);
				weapon.rotation = weapon.rotation_start + 90.0f;
				player_attack.position = (Vector2){
					player.position.x - weapon.offset.x + player.direction.x * 20,
					player.position.y - weapon.offset.y + player.direction.y * 20
				};
				player_attack.active = player_attack.duration;
				sprite_set_frame(&weapon.effect, 3);
			}
			if (player_attack.active > 0.0f) {
				for (int i = 0; i < arrlenu(enemies); i++) {
					if (!enemies[i].dead) {
						if (CheckCollisionCircles(enemies[i].position, enemies[i].radius, player_attack.position, player_attack.radius)) {
							bool take_damage = true;
							for (int j = 0; j < arrlenu(player_attack.enemies_hit); j++) {
								if (player_attack.enemies_hit[j] == i) {
									take_damage = false;
								}
							}
							if (take_damage) {
								camera_shake_x = MAX(camera_shake_x, 4);
								int hit_sound = GetRandomValue(0, 1);
								if (hit_sound == 0) PlaySound(sfx_enemy_hit1);
								else if (hit_sound == 1) PlaySound(sfx_enemy_hit2);
								enemies[i].lives -= 1;
								arrput(player_attack.enemies_hit, i);
								if (enemies[i].lives <= 0) {
									player.lives += 1;
									player.lives = MIN(player.lives, 5);
									enemies[i].dead = true;
								}
							}
						}
					}
				}
				sprite_animate(&weapon.effect);
				player_attack.active -= GetFrameTime();
				if (player_attack.active <= 0.0f) {
					player_attack.active = 0.0f;
					for (int i = arrlenu(player_attack.enemies_hit) - 1; i > -1; i--) {
						arrdel(player_attack.enemies_hit, i);
					}
					sprite_set_frame(&weapon.effect, 3);
				}
			}

			// simulate big guy
			// if (big_guy.state != DEAD) {
			// 	float big_guy_to_player = Vector2Length(Vector2Subtract(big_guy.position, player.position));
			// 	Vector2 big_guy_to_player_dir = Vector2Subtract(big_guy.position, player.position);
			// 	big_guy_to_player_dir = Vector2Normalize(big_guy_to_player_dir);
			// 	if (big_guy.state == MOVING) {
			// 		big_guy.position = Vector2MoveTowards(
			// 			big_guy.position, player_pos, 60.0f * GetFrameTime()
			// 		);
			// 		if (big_guy_to_player <= 64.0f) {
			// 			big_guy.timer = 1.0f;
			// 			big_guy.state = SHOOTING;
			// 		}
			// 	} else if (big_guy.state == SHOOTING) {
			// 		big_guy.timer -= GetFrameTime();
			// 		if (big_guy.timer <= 0.0f) {
			// 			big_guy.timer = 0.0f;
			// 			BigGuyBullet bullet = { big_guy.position, atan2(big_guy_to_player_dir.y, big_guy_to_player_dir.x) * RAD2DEG, 6.0f, 3.0f };
			// 			arrput(big_guy.bullets, bullet);
			// 			big_guy.state = MOVING;
			// 		}
			// 	}
			// }

			for (int i = 0; i < arrlenu(enemy_attacks); i++) {
				if (enemy_attacks[i].active > 0.0f) {
					if (player.lives > 0) {
						if (!enemy_attacks[i].hit_player && CheckCollisionCircles(player.position, 8, enemy_attacks[i].position, enemy_attacks[i].radius)) {
							enemy_attacks[i].hit_player = true;
							camera_shake_x = MAX(camera_shake_x, 4);
							// int hit_sound = GetRandomValue(0, 1);
							// if (hit_sound == 0) PlaySound(sfx_enemy_hit1);
							PlaySound(sfx_hit);
							player.lives -= 1;
						}
					}
					enemy_attacks[i].active -= GetFrameTime();
					if (enemy_attacks[i].active <= 0.0f) {
						enemy_attacks[i].active = 0.0f;
					}
				}
			}

			// check items
			for (int i = 0; i < arrlenu(items); i++) {
				Vector2 item_center_position = Vector2Add(items[i].position, (Vector2){ items[i].src_rect.width * 0.5f, items[i].src_rect.height * 0.5f });
				float item_distance_to_player = Vector2Length(Vector2Subtract(item_center_position, player.position));

				if (item_distance_to_player < 32.0f) {
					items[i].alpha = Lerp(items[i].alpha, 1.0f, 6.0f * GetFrameTime());

					if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
						items[i].alpha = 1.0f;
						item_handle_interact(&items[i]);
					}
				} else {
					items[i].alpha -= 6.0f * GetFrameTime();
					if (items[i].alpha < 0.0f) items[i].alpha = 0.0f;
				}
			}
		} else {
			if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
				set_next_screen(TITLE);
			}
		}
	} else if (game_state == DIALOGUE) {
		update_dialogue();
	}

	camera_pos = Vector2Lerp(camera_pos, Vector2Clamp(
			(Vector2){ player.position.x, player.position.y },
			(Vector2){ screen_width * 0.5f, screen_height * 0.5f },
			(Vector2){ tilemap.width * tilemap.tile_width - screen_width * 0.5f, tilemap.height * tilemap.tile_height - screen_height * 0.5f }
		), 6.0f * GetFrameTime()
	);
	camera.target = (Vector2){
		(int)camera_pos.x + camera_shake_x,
		(int)camera_pos.y + -camera_shake_x
	};

	Vector2 cam_shake = Vector2MoveTowards((Vector2){camera_shake_x, 0}, Vector2Zero(), 1.0f);
	camera_shake_x = -cam_shake.x;
}

static int compare_enemies_depth(const void* a, const void* b) {
	Enemy* itemA = (Enemy*)a;
	Enemy* itemB = (Enemy*)b;
	return itemA->position.y - itemB->position.y;
}

void gameplay_render()
{
	// Vector2 mouse_pos = get_screen_mouse_pos();

	BeginMode2D(camera);

	render_tilemap(&tilemap);

	qsort(enemies, arrlenu(enemies), sizeof(Enemy), compare_enemies_depth);

	// draw dead enemies
	for (int i = 0; i < arrlenu(enemies); i++) {
		if (!enemies[i].dead) continue;
		DrawCircleV(Vector2Add(enemies[i].position, (Vector2){0, 4.0f}), enemies[i].radius, (Color){0x19, 0x30, 0x2b, 0xff});
	}

	// draw alive enemies
	for (int i = 0; i < arrlenu(enemies); i++) {
		if (enemies[i].dead) continue;
		// DrawCircleV(enemies[i].position, enemies[i].radius, GREEN);
		// DrawCircleV(enemies[i].position, enemies[i].radius, GREEN);
		sprite_render(&enemies[i].sprite, enemies[i].position);
	}

	for (int i = 0; i < arrlenu(items); i++) {
		DrawTextureRec(items_texture, items[i].src_rect, items[i].position, WHITE);
	}

	// draw player
	// sprite_render(&player.sprite, player.position);
	player_render(&player);

	// render weapon
	DrawTexturePro(weapon.texture,
		(Rectangle){ 0, 0, weapon.texture.width, weapon.texture.height },
		(Rectangle){ player.position.x - weapon.offset.x + player.direction.x * 4, player.position.y - weapon.offset.y + player.direction.y * 4, weapon.texture.width, weapon.texture.height },
		weapon.origin, atan2(player.direction.y, player.direction.x) * RAD2DEG + weapon.rotation, WHITE
	);
	// render attack
	if (player_attack.active > 0.0f) {
		sprite_render_rotation(
			&weapon.effect,
			(Vector2){ player.position.x - weapon.offset.x + player.direction.x * 4, player.position.y - weapon.offset.y + player.direction.y * 4 },
			atan2(player.direction.y, player.direction.x) * RAD2DEG
		);
		// DrawCircle(attack.position.x, attack.position.y, attack.radius, (Color){RED.r, RED.g, RED.b, 127});
	}
	for (int i = 0; i < arrlenu(enemy_attacks); i++) {
		if (enemy_attacks[i].active > 0.0f) {
			DrawCircle(enemy_attacks[i].position.x, enemy_attacks[i].position.y, enemy_attacks[i].radius, (Color){RED.r, RED.g, RED.b, 127});
		}
	}

	// draw items
	for (int i = 0; i < arrlenu(items); i++) {
		Vector2 item_center_position = Vector2Add(items[i].position, (Vector2){ items[i].src_rect.width * 0.5f, items[i].src_rect.height * 0.5f });

		float item_interact_text_width = MeasureTextEx(shared_font, string_interact[game_language], shared_font_size, 1.0f).x;
		Vector2 item_interact_text_pos = { item_center_position.x - item_interact_text_width * 0.5f, items[i].position.y - shared_font_size - 6 };
		DrawRectangle(item_interact_text_pos.x - 2, item_interact_text_pos.y - 2, item_interact_text_width + 4, shared_font_size + 4, (Color){ 0x42, 0x3e, 0x0a, 127 * items[i].alpha });
		DrawTextEx(
			shared_font, string_interact[game_language],
			(Vector2){ (int)item_interact_text_pos.x, (int)item_interact_text_pos.y + 2 },
			shared_font_size, 1.0f, (Color){ 0x0, 0x0, 0x0, 63 * items[i].alpha }
		);
		DrawTextEx(
			shared_font, string_interact[game_language],
			(Vector2){ (int)item_interact_text_pos.x, (int)item_interact_text_pos.y },
			shared_font_size, 1.0f, (Color){ 0xff, 0xff, 0xff, 255 * items[i].alpha }
		);
	}

	// render big guy
	// if (big_guy.state != DEAD) {
	// 	DrawTexture(big_guy_texture, big_guy.position.x, big_guy.position.y, WHITE);

	// 	for (int i = 0; i < arrlenu(big_guy.bullets); i++) {
	// 		DrawCircleV(big_guy.bullets[i].position, big_guy.bullets[i].radius, RED);
	// 	}
	// }

	EndMode2D();

	// draw dialogue
	render_dialogue();

	Vector2 title_pos = (Vector2){ screen_width * 0.5f - MeasureTextEx(shared_font, room_title, shared_font_size, 1.0f).x * 0.5f, screen_height * 0.5f - shared_font_size * 0.5f };
	DrawTextEx(shared_font, room_title, Vector2Add(title_pos, (Vector2){ 0.0f, 1.0f }), shared_font_size, 1.0f, (Color){BLACK.r, BLACK.g, BLACK.b, 255 * room_title_alpha});
	DrawTextEx(shared_font, room_title, (Vector2){ (int)title_pos.x, (int)title_pos.y }, shared_font_size, 1.0f, (Color){WHITE.r, WHITE.g, WHITE.b, 255 * room_title_alpha});

	if (player.lives <= 0) {
		DrawRectangle(0, 0, screen_width, screen_height, (Color){0x5E, 0x00, 0x00, 127});
	}
}
