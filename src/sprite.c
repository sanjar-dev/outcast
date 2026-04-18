#include "sprite.h"

void sprite_animate(Sprite *sprite)
{
	float delta = GetFrameTime();
	sprite->timer -= delta;
	if (sprite->timer <= 0.0f) {
		sprite->current_frame += 1;
		if (sprite->fps > 0) sprite->timer = 1.0f / sprite->fps;
	}
}

void sprite_render(Sprite *sprite, Vector2 position)
{
	Rectangle current_frame = sprite->animation.frames[sprite->current_frame % arrlenu(sprite->animation.frames)];
	Vector2 dest_pos = {
		position.x - current_frame.width * sprite->origin.x,
		position.y - current_frame.height * sprite->origin.y
	};
	DrawTextureRec(sprite->animation.texture, current_frame, dest_pos, sprite->tint);
	DrawRectangleLines(dest_pos.x, dest_pos.y, current_frame.width, current_frame.height, GREEN);
	DrawPixel(position.x, position.y, RED);
}

void sprite_set_frame(Sprite *sprite, int frame)
{
	sprite->current_frame = frame;
	sprite->timer = 0.0f;
}

Sprite create_sprite(Animation animation, Vector2 origin, Color tint, int fps)
{
	Sprite sprite = {
		.animation = animation,
		.origin = origin,
		.tint = tint,
		.fps = fps,
		.current_frame = 0,
		.timer = 0.0f
	};
	return sprite;
}

Animation create_animation_from_texturesheet(Texture2D texture, int width, int height)
{
	if (texture.width <= 0 || texture.height <= 0) {
		return (Animation){ texture, NULL };
	}
	int hframes = texture.width / width;
	int vframes = texture.height / height;
	Rectangle *frames = NULL;
	for (int i = 0; i < vframes; i++) {
		for (int j = 0; j < hframes; j++) {
			Rectangle frame = (Rectangle){ width * j, height * i, width, height };
			arrput(frames, frame);
		}
	}
	return (Animation){ texture, frames };
}

void destroy_animation(Animation animation)
{
	arrfree(animation.frames);
}
