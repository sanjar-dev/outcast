#pragma once

#include <raylib.h>
#include <raymath.h>
#include "sprite.h"

/*

	Sprite
		* A part of a texture.

	Animation
		* Multiple parts of a texture.

	AnimatedSprite
		* Required state to render Animation in a sequence.

*/

typedef enum {
	FREE,
	HURT,
	DEAD,
} PlayerState;

typedef struct {
	PlayerState state;
	// AnimatedSprite sprite;
	Vector2 position;
	Vector2 velocity;
	Vector2 direction;
	int lives;
	Sprite sprite;
	Animation anim_right;
	Animation anim_left;
	Animation anim_down;
	Animation anim_up;
} Player;

extern Player 	player_create(int x, int y, Animation right, Animation left, Animation down, Animation up);
extern void 	player_cleanup(Player *player);
extern void 	player_update(Player *player);
extern void 	player_render(Player *player);

extern void 	player_take_damage(Player *player, int damage);
