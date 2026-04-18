#include <raylib.h>
#include "shared.h"
#include "screens.h"

#define STB_DS_IMPLEMENTATION
#include "stb_ds.h"

#ifdef PLATFORM_WEB
#include <emscripten/emscripten.h>
#endif

static bool exiting = false;

void iterate()
{
	// update current screen
	// SCREEN MUST BE INITIALIZED BEFOREHAND
	current_screen_update();

	// cleaning up if next screen requested or exit when requested
	// SCREEN MUST BE CLEANED UP AFTER
	if (next_screen == EXIT) {
		exiting = true;
		return;
	} else if (current_screen != next_screen) {
		current_screen_cleanup();
		current_screen = next_screen;
		current_screen_init();
	}

	// rendering to screen render target
	BeginTextureMode(screen_render_target);
		ClearBackground(RAYWHITE);
		current_screen_render();
	EndTextureMode();

	// rendering to window
	BeginDrawing();
		ClearBackground(BLACK);
		DrawTexturePro(screen_render_target.texture,
			(Rectangle){ 0.0f, 0.0f, screen_render_target.texture.width, -screen_render_target.texture.height },
			(Rectangle){ 0.0f, 0.0f, GetScreenWidth(), GetScreenHeight() },
			(Vector2){ 0.0f, 0.0f }, 0.0f, WHITE
		);
		DrawFPS(16, 16);
	EndDrawing();
}

int main(int argc, char *argv[])
{
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(window_base_width, window_base_height, "Game");
	SetExitKey(0);

	shared_init();
	current_screen_init();

#ifdef PLATFORM_WEB
	emscripten_set_main_loop(iterate, 0, 1);
#else
	SetTargetFPS(60);
	while (!WindowShouldClose()) {
		iterate();
		if (exiting) break;
	}
#endif

	current_screen_cleanup();
	shared_cleanup();

	CloseWindow();

	return 0;
}
