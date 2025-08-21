//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
/*
 * Romeo and Juliet Maze Program
 * Generates a maze using procedural generation
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 100
#define MAP_HEIGHT 100
#define TILE_SIZE 5

typedef struct {
    int x;
    int y;
} Tile;

typedef struct {
    int width;
    int height;
    Tile tiles[MAP_WIDTH][MAP_HEIGHT];
} Map;

void print_map(Map map) {
    for (int y = 0; y < map.height; y++) {
        for (int x = 0; x < map.width; x++) {
            Tile tile = map.tiles[x][y];
            printf("%d ", tile.x);
        }
        printf("\n");
    }
}

void generate_maze(Map *map) {
    srand(time(NULL));
    int num_tiles = map->width * map->height;
    int num_remaining_tiles = num_tiles;
    int current_tile_index = rand() % num_tiles;
    Tile current_tile = map->tiles[current_tile_index / map->width][current_tile_index % map->height];

    while (num_remaining_tiles > 0) {
        int num_neighbors = 0;
        int neighbors[4];
        if (current_tile.x > 0) {
            neighbors[num_neighbors++] = current_tile.x - 1;
        }
        if (current_tile.x < map->width - 1) {
            neighbors[num_neighbors++] = current_tile.x + 1;
        }
        if (current_tile.y > 0) {
            neighbors[num_neighbors++] = current_tile.y - 1;
        }
        if (current_tile.y < map->height - 1) {
            neighbors[num_neighbors++] = current_tile.y + 1;
        }

        if (num_neighbors > 0) {
            int neighbor_index = rand() % num_neighbors;
            Tile neighbor = map->tiles[neighbors[neighbor_index] / map->width][neighbors[neighbor_index] % map->height];
            map->tiles[current_tile.x][current_tile.y].x = neighbor.x;
            map->tiles[current_tile.x][current_tile.y].y = neighbor.y;
            num_remaining_tiles--;
        }

        current_tile_index = (current_tile_index + 1) % num_tiles;
        current_tile = map->tiles[current_tile_index / map->width][current_tile_index % map->height];
    }
}

int main() {
    Map map;
    map.width = MAP_WIDTH;
    map.height = MAP_HEIGHT;

    for (int y = 0; y < map.height; y++) {
        for (int x = 0; x < map.width; x++) {
            map.tiles[x][y].x = x * TILE_SIZE;
            map.tiles[x][y].y = y * TILE_SIZE;
        }
    }

    generate_maze(&map);
    print_map(map);

    return 0;
}