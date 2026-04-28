#pragma once

#include <raylib.h>

static Rectangle player_move_right_frames[] = {
	{ 0.0f, 96.0f, 32.0f, 32.0f },
	{ 32.0f, 96.0f, 32.0f, 32.0f },
	{ 64.0f, 96.0f, 32.0f, 32.0f },
	{ 96.0f, 96.0f, 32.0f, 32.0f },
};

static Rectangle player_move_left_frames[] = {
	{ 0.0f, 32.0f, 32.0f, 32.0f },
	{ 32.0f, 32.0f, 32.0f, 32.0f },
	{ 64.0f, 32.0f, 32.0f, 32.0f },
	{ 96.0f, 32.0f, 32.0f, 32.0f },
};

static Rectangle player_move_down_frames[] = {
	{ 0.0f, 0.0f, 32.0f, 32.0f },
	{ 32.0f, 0.0f, 32.0f, 32.0f },
	{ 64.0f, 0.0f, 32.0f, 32.0f },
	{ 96.0f, 0.0f, 32.0f, 32.0f },
};

static Rectangle player_move_up_frames[] = {
	{ 0.0f, 64.0f, 32.0f, 32.0f },
	{ 32.0f, 64.0f, 32.0f, 32.0f },
	{ 64.0f, 64.0f, 32.0f, 32.0f },
	{ 96.0f, 64.0f, 32.0f, 32.0f },
};

static const Rectangle player_move_ld_frames[] = {
	{ 0.0f, 128.0f, 32.0f, 32.0f },
	{ 32.0f, 128.0f, 32.0f, 32.0f },
	{ 64.0f, 128.0f, 32.0f, 32.0f },
	{ 96.0f, 128.0f, 32.0f, 32.0f },
};

static const Rectangle player_move_rd_frames[] = {
	{ 0.0f, 160.0f, 32.0f, 32.0f },
	{ 32.0f, 160.0f, 32.0f, 32.0f },
	{ 64.0f, 160.0f, 32.0f, 32.0f },
	{ 96.0f, 160.0f, 32.0f, 32.0f },
};

static Rectangle weapon_effect_frames[] = {
	(Rectangle){ 0.0f, 0.0f, 32.0f, 32.0f },
	(Rectangle){ 32.0f, 0.0f, 32.0f, 32.0f },
	(Rectangle){ 64.0f, 0.0f, 32.0f, 32.0f },
	(Rectangle){ 96.0f, 0.0f, 32.0f, 32.0f },
};
