//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: creative
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 80
#define HEIGHT 45

enum tile_type {
    WALL,
    FLOOR,
    DOOR,
    ENEMY,
    ITEM,
    PLAYER
};

struct tile {
    enum tile_type type;
    char symbol;
};

struct tile generate_tile() {
    enum tile_type type = WALL;
    char symbol = '#';

    if (rand() % 2 == 0) {
        type = FLOOR;
        symbol = '.';
    }

    return (struct tile) {
       .type = type,
       .symbol = symbol
    };
}

void generate_map(struct tile map[HEIGHT][WIDTH]) {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            map[y][x] = generate_tile();
        }
    }
}

void print_map(struct tile map[HEIGHT][WIDTH]) {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", map[y][x].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    struct tile map[HEIGHT][WIDTH];
    generate_map(map);
    print_map(map);

    return 0;
}