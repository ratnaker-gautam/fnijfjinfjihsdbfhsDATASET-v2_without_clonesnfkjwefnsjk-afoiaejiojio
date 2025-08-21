//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAP_WIDTH 20
#define MAP_HEIGHT 10

typedef struct {
    int x, y;
} Point;

typedef enum {
    WALL = '#',
    FLOOR = '.',
    DOOR = '+',
    PLAYER = '@',
    ENEMY = 'E',
    ITEM = '*'
} Tile;

void generate_map(Tile map[MAP_HEIGHT][MAP_WIDTH]) {
    srand(time(NULL));

    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            map[i][j] = rand() % 2 == 0? WALL : FLOOR;
        }
    }

    map[0][0] = DOOR;
    map[MAP_HEIGHT - 1][MAP_WIDTH - 1] = DOOR;
}

void print_map(const Tile map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Tile map[MAP_HEIGHT][MAP_WIDTH];
    generate_map(map);
    print_map(map);

    return 0;
}