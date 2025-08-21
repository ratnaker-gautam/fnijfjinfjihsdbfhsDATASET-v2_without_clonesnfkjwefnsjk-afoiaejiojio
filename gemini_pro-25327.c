//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAP_SIZE 20

typedef enum {
    EMPTY,
    WALL,
    PLAYER,
    ENEMY
} Tile;

struct map {
    Tile tiles[MAP_SIZE][MAP_SIZE];
};

void generate_map(struct map *map) {
    srand(time(NULL));
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (rand() % 100 < 20) {
                map->tiles[i][j] = WALL;
            } else {
                map->tiles[i][j] = EMPTY;
            }
        }
    }
    map->tiles[0][0] = PLAYER;
    map->tiles[MAP_SIZE - 1][MAP_SIZE - 1] = ENEMY;
}

void print_map(struct map *map) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            switch (map->tiles[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case PLAYER:
                    printf("@");
                    break;
                case ENEMY:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    struct map map;
    generate_map(&map);
    print_map(&map);
    return 0;
}