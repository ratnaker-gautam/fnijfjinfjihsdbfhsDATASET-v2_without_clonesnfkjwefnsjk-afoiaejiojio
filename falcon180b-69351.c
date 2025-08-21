//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAP_SIZE (HEIGHT * WIDTH)
#define MAX_MONSTERS 10
#define MAX_ITEMS 20

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

Tile wall = { '#', 0 };
Tile floor = { '.', 0 };
Tile player = { '@', 0 };

void init_map(Tile map[MAP_SIZE]) {
    for (int i = 0; i < MAP_SIZE; ++i) {
        map[i] = wall;
    }
}

void print_map(Tile map[MAP_SIZE]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%c", map[y * WIDTH + x].symbol);
        }
        printf("\n");
    }
}

void generate_map(Tile map[MAP_SIZE]) {
    for (int i = 0; i < MAX_MONSTERS; ++i) {
        Point monster = { rand() % WIDTH, rand() % HEIGHT };
        map[monster.y * WIDTH + monster.x] = floor;
    }

    for (int i = 0; i < MAX_ITEMS; ++i) {
        Point item = { rand() % WIDTH, rand() % HEIGHT };
        map[item.y * WIDTH + item.x] = floor;
    }
}

int main() {
    srand(time(0));

    Tile map[MAP_SIZE];
    init_map(map);
    generate_map(map);

    while (1) {
        print_map(map);

        if (getchar() == 'q') {
            break;
        }
    }

    return 0;
}