#pragma once

#include <raylib.h>
#include <raymath.h>

typedef struct {
	Rectangle rect;
	int lives;
	float speed;
} Player;

typedef struct {
	bool dead;
	Vector2 position;
	float radius;
	float speed;
} Enemy;

extern void gameplay_init();
extern void gameplay_cleanup();
extern void gameplay_update();
extern void gameplay_render();
