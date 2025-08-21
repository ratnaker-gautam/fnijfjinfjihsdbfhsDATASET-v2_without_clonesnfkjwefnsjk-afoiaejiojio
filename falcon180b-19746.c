//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 45
#define NUM_ROOMS 30

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

Tile wall = {'#', 0};
Tile floor = {'.', 0};
Tile door = {'+', 0};
Tile player = {'@', 0};

void init_tiles() {
    wall.color = 1;
    floor.color = 2;
    door.color = 3;
    player.color = 4;
}

void generate_map(Tile map[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map[i][j] = wall;
        }
    }

    int num_doors = 0;
    while (num_doors < NUM_ROOMS) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (map[y][x].color == 3);

        map[y][x] = door;
        num_doors++;
    }

    map[0][0] = floor;
    map[HEIGHT - 1][WIDTH - 1] = floor;
}

void print_map(Tile map[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_tiles();
    Tile map[HEIGHT][WIDTH];
    generate_map(map);
    print_map(map);

    return 0;
}