#include "tilemap.h"
#include "cJSON.h"

Tilemap create_tilemap(int width, int height, int tile_width, int tile_height, Texture2D texture)
{
	Tilemap tilemap = { width, height, tile_width, tile_height, texture, NULL };
	tilemap.tiles_amount = width * height;
	tilemap.tiles = MemAlloc(sizeof(Tile) * tilemap.tiles_amount);
	for (int i = 0; i < tilemap.tiles_amount; i++) {
		tilemap.tiles[i] = (Tile){ 1, 0 };
	}
	return tilemap;
}

void csv_tiles_to_tilemap(int tiles[], int tile_count, Tilemap tilemap)
{
	int htiles = tilemap.texture.width / tilemap.tile_width;
	// int vtiles = tilemap.texture.height / tilemap.tile_height;
	for (int i = 0; i < tile_count; i++) {
		tilemap.tiles[i] = (Tile){ tiles[i] % htiles, tiles[i] / htiles };
	}
}

void json_to_tilemap(Tilemap *tilemap, char* map_json)
{
	int htiles = tilemap->texture.width / tilemap->tile_width;
	cJSON *parsed_map_json = cJSON_Parse(map_json);

	const cJSON *layers = cJSON_GetObjectItemCaseSensitive(parsed_map_json, "layers");
	const cJSON *layer = NULL;
	cJSON_ArrayForEach(layer, layers) {
		cJSON *layer_type = cJSON_GetObjectItemCaseSensitive(layer, "type");
		if (cJSON_IsString(layer_type) && TextIsEqual(layer_type->valuestring, "tilelayer")) {
			cJSON *layer_data = cJSON_GetObjectItemCaseSensitive(layer, "data");
			cJSON *data = NULL;
			int i = 0;
			cJSON_ArrayForEach(data, layer_data) {
				if (cJSON_IsNumber(data)) {
					int tile = data->valueint - 1;
					tilemap->tiles[i] = (Tile){ tile % htiles, tile / htiles };
				}
				i++;
			}
		}
	}

	cJSON_Delete(parsed_map_json);
}

void destroy_tilemap(Tilemap *tilemap)
{
	MemFree(tilemap->tiles);
}

void render_tilemap(Tilemap *tilemap)
{
	for (int yy = 0; yy < tilemap->height; yy++) {
		for (int xx = 0; xx < tilemap->width; xx++) {
			Tile current_tile = tilemap->tiles[xx + yy * tilemap->width];
			DrawTextureRec(tilemap->texture, (Rectangle){
				current_tile.x * tilemap->tile_width, current_tile.y * tilemap->tile_height,
				tilemap->tile_width, tilemap->tile_height
			}, (Vector2){ xx * tilemap->tile_width, yy * tilemap->tile_height }, WHITE);
		}
	}
}
