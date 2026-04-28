#include "core/sprite.h"

Sprite sprite_create(Texture2D texture, Rectangle src_rect, Vector2 origin, Color tint)
{
	Sprite sprite = {
		.texture 	= texture,
		.src_rect 	= src_rect,
		.origin 	= origin,
		.tint 		= tint,
	};
	return sprite;
}

void sprite_render(Sprite sprite, Vector2 position)
{
	DrawTexturePro(
		sprite.texture,
		sprite.src_rect,
		(Rectangle){ (int)position.x, (int)position.y, sprite.src_rect.width, sprite.src_rect.height },
		sprite.origin,
		sprite.rotation,
		sprite.tint
	);
}

AnimatedSprite animated_sprite_create(Animation animation, Vector2 origin, Color tint, float rotation, float fps)
{
	AnimatedSprite animated_sprite = {
		.animation 	= animation,
		.origin 	= origin,
		.tint 		= tint,
		.rotation 	= rotation,
		.fps 		= fps,
		.timer 		= 0.0f,
		.frame 		= 0
	};
	return animated_sprite;
}

void animated_sprite_update(AnimatedSprite *animated_sprite, float delta_time)
{
	animated_sprite->timer += delta_time;
	if (animated_sprite->timer >= 1.0f / animated_sprite->fps) {
		animated_sprite->frame += 1;
		animated_sprite->timer = 0.0f;
	}
}

void animated_sprite_set_animation(AnimatedSprite *animated_sprite, Animation animation)
{
	animated_sprite->animation = animation;
}

void animated_sprite_set_fps(AnimatedSprite *animated_sprite, float fps)
{
	animated_sprite->fps = fps;
}

void animated_sprite_set_frame(AnimatedSprite *animated_sprite, int frame)
{
	animated_sprite->frame = frame;
	animated_sprite->timer = 0.0f;
}

void animated_sprite_render(AnimatedSprite animated_sprite, Vector2 position)
{
	Rectangle current_frame_src_rect = animated_sprite.animation.frames[animated_sprite.frame % animated_sprite.animation.frame_count];
	DrawTexturePro(
		animated_sprite.animation.texture,
		current_frame_src_rect,
		(Rectangle){ (int)position.x, (int)position.y, current_frame_src_rect.width, current_frame_src_rect.height },
		animated_sprite.origin,
		animated_sprite.rotation,
		animated_sprite.tint
	);
}
