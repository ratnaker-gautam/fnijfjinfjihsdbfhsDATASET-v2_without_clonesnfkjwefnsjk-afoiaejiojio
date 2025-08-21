//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAP_SIZE (WIDTH * HEIGHT)

enum tile_type {
    TILE_EMPTY = 0,
    TILE_WALL = '#',
    TILE_FLOOR = '.'
};

struct tile {
    enum tile_type type;
    int x, y;
};

void generate_map(struct tile map[HEIGHT][WIDTH]) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            map[i][j].type = TILE_WALL;
        }
    }

    map[0][0].type = TILE_FLOOR;
    map[HEIGHT - 1][WIDTH - 1].type = TILE_FLOOR;

    int num_rooms = rand() % 5 + 3;

    for (int i = 0; i < num_rooms; ++i) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int w = rand() % 5 + 3;
        int h = rand() % 5 + 3;

        for (int j = 0; j < h; ++j) {
            for (int k = 0; k < w; ++k) {
                map[(y + j) % HEIGHT][(x + k) % WIDTH].type = TILE_FLOOR;
            }
        }
    }
}

void print_map(const struct tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", map[i][j].type == TILE_WALL? '#' : '.');
        }
        printf("\n");
    }
}

int main() {
    struct tile map[HEIGHT][WIDTH];

    generate_map(map);
    print_map(map);

    return 0;
}