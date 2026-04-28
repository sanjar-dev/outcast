// action/input system to give any input an abstract name and use it everywhere just by its name
// actions can map keyboard/mouse/controller inputs to themselves
// can check if pressed, held down, released

#pragma once

#include <stdbool.h>
#include <raylib.h>

typedef enum {
	KEYBOARD,
	MOUSE,
	CONTROLLER,
} ActionType;

typedef union {
	int keyboard_key;
	int mouse_button;
	int controller_input;
} Actions;

typedef struct {
	ActionType action_type;
	Actions action;
} Action;

extern bool action_get_pressed();
extern bool action_get_down();
extern bool action_get_released();
