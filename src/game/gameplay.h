#pragma once

#include <stdbool.h>
#include <raylib.h>
#include <raymath.h>
#include "core/sprite.h"
#include "game/screens.h"
#include "game/player.h"

typedef enum {
	SEARCH,
	FOLLOW,
	ATTACK,
} EnemyState;

typedef struct {
	bool dead;
	Vector2 position;
	Sprite sprite;
	float radius;
	float speed;
	int lives;
	float search_radius;
	EnemyState state;
	float enemy_cooldown;
} Enemy;

typedef struct {
	Vector2 position;
	float radius;
	int *enemies_hit;
	float duration;
	float active;
	bool hit_player;
} Attack;

typedef struct {
	Player *player;
	Texture2D texture;
	Vector2 origin;
	Vector2 offset;
	Attack *attack;
	float rotation;
	float rotation_start;
	AnimatedSprite effect;
} Weapon;

typedef enum {
	ECHO_SHARD,
	GATE,
	ROSE,
} ItemType;

typedef struct {
	Rectangle src_rect;
	Vector2 position;
	float alpha;
	ItemType type;
	GameplayMap gate_dest;
} Item;

// typedef struct {
	// Vector2 position;
	// float direction;
	// float radius;
	// float lifetime;
// } BigGuyBullet;

// typedef enum {
	// MOVING,
	// SHOOTING,
	// DYING,
	// DEAD,
// } BigGuyState;

// typedef struct {
	// Vector2 position;
	// Vector2 offset;
	// float radius;
	// float timer;
	// int lives;
	// BigGuyState state;
	// BigGuyBullet *bullets;
// } BigGuy;

extern void gameplay_init();
extern void gameplay_cleanup();
extern void gameplay_update();
extern void gameplay_render();
