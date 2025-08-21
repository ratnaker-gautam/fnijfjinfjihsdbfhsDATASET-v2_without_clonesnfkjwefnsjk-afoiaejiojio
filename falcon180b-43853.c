//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    STAR_SYSTEM = 0,
    ASTEROID_BELT,
    GAS_GIANT,
    PLANET,
    MOON,
    BLACK_HOLE,
    WARP_GATE,
    NUM_TILES
};

typedef struct {
    int x, y;
} Point;

typedef struct {
    char name[64];
    int resources;
    int population;
    int tech_level;
} Planet;

typedef struct {
    Point location;
    int tile_type;
    Planet planet;
} Tile;

Tile map[NUM_TILES];

void init_map() {
    srand(time(NULL));

    for (int i = 0; i < NUM_TILES; ++i) {
        map[i].location.x = rand() % 100;
        map[i].location.y = rand() % 100;

        switch (rand() % NUM_TILES) {
            case STAR_SYSTEM:
                map[i].tile_type = STAR_SYSTEM;
                break;
            case ASTEROID_BELT:
                map[i].tile_type = ASTEROID_BELT;
                break;
            case GAS_GIANT:
                map[i].tile_type = GAS_GIANT;
                break;
            case PLANET:
                map[i].tile_type = PLANET;
                map[i].planet.resources = rand() % 100;
                map[i].planet.population = rand() % 1000;
                map[i].planet.tech_level = rand() % 10;
                break;
            case MOON:
                map[i].tile_type = MOON;
                break;
            case BLACK_HOLE:
                map[i].tile_type = BLACK_HOLE;
                break;
            case WARP_GATE:
                map[i].tile_type = WARP_GATE;
                break;
        }
    }
}

void print_map() {
    for (int i = 0; i < NUM_TILES; ++i) {
        switch (map[i].tile_type) {
            case STAR_SYSTEM:
                printf("*");
                break;
            case ASTEROID_BELT:
                printf("#");
                break;
            case GAS_GIANT:
                printf("@");
                break;
            case PLANET:
                printf("%c", 'A' + map[i].planet.tech_level);
                break;
            case MOON:
                printf("o");
                break;
            case BLACK_HOLE:
                printf("x");
                break;
            case WARP_GATE:
                printf("w");
                break;
        }
    }
}

int main() {
    init_map();
    print_map();

    return 0;
}