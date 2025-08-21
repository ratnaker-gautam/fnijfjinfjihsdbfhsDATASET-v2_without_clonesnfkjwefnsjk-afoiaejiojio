//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAP_SIZE (WIDTH * HEIGHT)

#define TILE_SIZE 8
#define TILE_COUNT (MAP_SIZE / (TILE_SIZE * TILE_SIZE))

enum tile_t {
    TILE_WALL = '#',
    TILE_FLOOR = '.',
    TILE_DOOR = '+'
};

void generate_map(char map[MAP_SIZE]) {
    int i, j;

    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            map[i * WIDTH + j] = TILE_WALL;
        }
    }

    int door_count = rand() % 3 + 2;

    for (i = 0; i < door_count; ++i) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        while (map[(y * WIDTH) + x]!= TILE_WALL) {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }

        map[(y * WIDTH) + x] = TILE_DOOR;
    }
}

void print_map(const char map[MAP_SIZE]) {
    int i, j;

    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf("%c", map[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char map[MAP_SIZE];
    generate_map(map);

    print_map(map);

    return 0;
}