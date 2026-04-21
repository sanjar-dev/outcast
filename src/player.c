#include "player.h"

const float player_speed_walk = 50.0f;
const float player_speed_run = 100.0f;

Player player_create(int x, int y, Animation right, Animation left, Animation down, Animation up)
{
	Player player = {
		.state = FREE,
		.sprite = (Sprite){
			.animation = right,
			.origin = (Vector2){ 16.0f, 32.0f },
			.tint = WHITE,
			.fps = 6,
			.current_frame = 0,
			.timer = 0.0f,
		},
		.position = (Vector2){ (float)x, (float)y },
		.velocity = Vector2Zero(),
		.direction = Vector2Zero(),
		.lives = 5,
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
		bool sprint = IsKeyDown(KEY_LEFT_SHIFT);

		// get input direction
		Vector2 input_dir = (Vector2){
			((IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) ? 1 : 0) - ((IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) ? 1 : 0),
			((IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) ? 1 : 0) - ((IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) ? 1 : 0)
		};

		if (input_dir.x != 0 || input_dir.y != 0) {
			input_dir = Vector2Normalize(input_dir);
			player->direction = input_dir;

			// update sprite animation
			if (player->direction.x != 0)
				player->sprite.animation = (player->direction.x > 0 ? player->anim_right : player->anim_left);
			if (player->direction.y != 0)
				player->sprite.animation = (player->direction.y > 0 ? player->anim_down : player->anim_up);

			// update sprite speed
			if (sprint) player->sprite.fps = 6;
			else player->sprite.fps = 3;

			sprite_animate(&player->sprite);
		} else {
			// put sprite to stand
			sprite_set_frame(&player->sprite, 0);
		}

		// apply input to velocity
		player->velocity.x = input_dir.x * (sprint ? player_speed_run : player_speed_walk) * GetFrameTime();
		player->velocity.y = input_dir.y * (sprint ? player_speed_run : player_speed_walk) * GetFrameTime();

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

void player_render(Player *player)
{
	switch (player->state) {
	case FREE:
		sprite_render(&player->sprite, player->position);
		break;
	case HURT:
		sprite_render(&player->sprite, player->position);
		break;
	case DEAD:
		sprite_render(&player->sprite, player->position);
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
