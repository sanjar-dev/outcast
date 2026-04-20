#pragma once

#include <stddef.h>
#include <raylib.h>

typedef struct {
	int x;
	int y;
} Tile;

typedef struct {
	int width;
	int height;
	int tile_width;
	int tile_height;
	Texture2D texture;
	Tile *tiles;
	size_t tiles_amount;
} Tilemap;

extern Tilemap create_tilemap(int width, int height, int tile_width, int tile_height, Texture2D texture);
extern void csv_tiles_to_tilemap(int tiles[], int tile_count, Tilemap tilemap);
extern void json_to_tilemap(Tilemap *tilemap, char* map_json);
extern void destroy_tilemap(Tilemap *tilemap);
extern void render_tilemap(Tilemap *tilemap);
