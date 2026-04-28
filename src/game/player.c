#include "game/player.h"

const float player_speed_walk = 50.0f;
const float player_speed_run = 100.0f;

Player player_create(int x, int y, Animation right, Animation left, Animation down, Animation up)
{
	AnimatedSprite animate_sprite = animated_sprite_create(right, (Vector2){ 16.0f, 32.0f }, WHITE, 0.0f, 6);

	Player player = {
		.state = FREE,
		.position = (Vector2){ (float)x, (float)y },
		.velocity = Vector2Zero(),
		.direction = Vector2Zero(),
		.lives = 5,
		.animation_state = ANIM_IDLE,
		.animated_sprite = animate_sprite,
		.anim_right = right,
		.anim_left = left,
		.anim_down = down,
		.anim_up = up,
	};
	return player;
}

void player_cleanup(Player *player)
{

}

void player_update(Player *player)
{
	switch (player->state) {
	case FREE:
		// get input sprint
		bool speed_modifier = IsKeyDown(KEY_LEFT_SHIFT);

		// get input direction
		Vector2 input_dir = (Vector2){
			((IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) ? 1 : 0) - ((IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) ? 1 : 0),
			((IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) ? 1 : 0) - ((IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) ? 1 : 0)
		};

		if (input_dir.x != 0 || input_dir.y != 0) {
			// update animation state
			if (player->animation_state == ANIM_IDLE) {
				animated_sprite_set_frame(&player->animated_sprite, 1);
			}
			player->animation_state = ANIM_MOVING;

			input_dir = Vector2Normalize(input_dir);
			player->direction = input_dir;

			// update sprite animation
			if (player->direction.x > 0) {
				animated_sprite_set_animation(&player->animated_sprite, player->anim_right);
			} else if (player->direction.x < 0) {
				animated_sprite_set_animation(&player->animated_sprite, player->anim_left);
			}
			if (player->direction.y > 0) {
				animated_sprite_set_animation(&player->animated_sprite, player->anim_down);
			} else if (player->direction.y < 0) {
				animated_sprite_set_animation(&player->animated_sprite, player->anim_up);
			}

			// update sprite speed
			if (speed_modifier)
				animated_sprite_set_fps(&player->animated_sprite, 3);
			else
				animated_sprite_set_fps(&player->animated_sprite, 6);
		} else {
			// update animation state
			player->animation_state = ANIM_IDLE;
			// put sprite to stand
			animated_sprite_set_frame(&player->animated_sprite, 0);
		}

		animated_sprite_update(&player->animated_sprite, GetFrameTime());

		// apply input to velocity
		player->velocity.x = input_dir.x * (speed_modifier ? player_speed_walk : player_speed_run) * GetFrameTime();
		player->velocity.y = input_dir.y * (speed_modifier ? player_speed_walk : player_speed_run) * GetFrameTime();

		// apply velocity to position
		player->position = Vector2Add(player->position, player->velocity);
		break;
	case HURT:
		break;
	case DEAD:
		break;
	default:
		break;
	}
}

void player_render(Player player)
{
	switch (player.state) {
	case FREE:
		animated_sprite_render(player.animated_sprite, player.position);
		break;
	case HURT:
		animated_sprite_render(player.animated_sprite, player.position);
		break;
	case DEAD:
		// animated_sprite_render(player->animated_sprite, player->position);
		break;
	default:
		break;
	}
}

void player_take_damage(Player *player, int damage)
{
	player->lives -= damage;
	if (player->lives <= 0) {
		player->lives = 0;
		player->state = DEAD;
	}
}

bool player_is_dead(Player player)
{
	return (player.state == DEAD) ? true : false;
}
