#pragma once

#include <raylib.h>
#include "stb_ds.h"

typedef struct {
	Texture2D texture;
	Rectangle *frames;
} Animation;

// sprite here means a texture with multiple frames
// don't be dumb and change frames during runtime
typedef struct {
	// Texture2D texture;
	// Rectangle *frames; // array of frames - doesn't manage memory
	Animation animation;
	Vector2 origin;
	Color tint;
	int fps;
	long current_frame;
	float timer;
} Sprite;

extern void sprite_animate(Sprite *sprite);
extern void sprite_render(Sprite *sprite, Vector2 position);
extern void sprite_render_rotation(Sprite *sprite, Vector2 position, float rotation);
extern void sprite_set_frame(Sprite *sprite, int frame);
// extern Sprite create_sprite(Texture2D texture, Rectangle* frames, Vector2 origin, Color tint, int fps);
extern Sprite create_sprite(Animation animation, Vector2 origin, Color tint, int fps);

// IF CREATED FRAMES THROUGH THESE FUNCTIONS, MUST BE FREED !!!
extern Animation create_animation_from_texturesheet(Texture2D texture, int width, int height);
extern Animation create_animation_from_frames(Texture2D texture, const Rectangle *frames, int frames_count);
extern void destroy_animation(Animation animation);
// extern void destroy_frames(Rectangle *frames);
