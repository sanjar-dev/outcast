#pragma once

#include <stdbool.h>
#include <raylib.h>
#include <raymath.h>
#include "core/sprite.h"

typedef enum {
	FREE,
	HURT,
	DEAD,
} PlayerState;

typedef enum {
	ANIM_IDLE,
	ANIM_MOVING,
	ANIM_HURT,
} PlayerAnimationState;

typedef struct {
	PlayerState state;
	Vector2 position;
	Vector2 velocity;
	Vector2 direction;
	int lives;
	PlayerAnimationState animation_state;
	AnimatedSprite animated_sprite;
	Animation anim_right;
	Animation anim_left;
	Animation anim_down;
	Animation anim_up;
} Player;

extern Player 	player_create(int x, int y, Animation right, Animation left, Animation down, Animation up);
extern void 	player_cleanup(Player *player);
extern void 	player_update(Player *player);
extern void 	player_render(Player player);

extern void 	player_take_damage(Player *player, int damage);
extern bool 	player_is_dead(Player player);
