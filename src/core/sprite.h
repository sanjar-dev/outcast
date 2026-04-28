#pragma once

#include <raylib.h>

/*
	Sprite
		* A part of a texture.

	AnimatedSprite
		* Required state to render Animation in a sequence.

	Animation
		* Array of multiple sprites.
*/

typedef struct {
	Texture2D 	texture;
	Rectangle 	src_rect;
	Vector2 	origin;
	Color 		tint;
	float 		rotation;
} Sprite;

typedef struct {
	Texture2D 	texture;
	Rectangle 	*frames;
	long 		frame_count;
} Animation;

typedef struct {
	Animation 	animation;
	Vector2 	origin;
	Color 		tint;
	float 		rotation;
	float 		fps;
	float 		timer;
	long 		frame;
} AnimatedSprite;

extern Sprite sprite_create(Texture2D texture, Rectangle src_rect, Vector2 origin, Color tint);
extern void sprite_render(Sprite sprite, Vector2 position);

extern AnimatedSprite animated_sprite_create(Animation animation, Vector2 origin, Color tint, float rotation, float fps);
extern void animated_sprite_update(AnimatedSprite *animated_sprite, float delta_time);
extern void animated_sprite_set_animation(AnimatedSprite *animated_sprite, Animation animation);
extern void animated_sprite_set_fps(AnimatedSprite *animated_sprite, float fps);
extern void animated_sprite_set_frame(AnimatedSprite *animated_sprite, int frame);
extern void animated_sprite_render(AnimatedSprite animated_sprite, Vector2 position);
