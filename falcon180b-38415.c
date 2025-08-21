//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11

enum tile_type {
    WALL = '#',
    FLOOR = '.',
    DOOR = '+',
    ENEMY = 'E'
};

void generate_map(char map[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            map[y][x] = rand() % 2? WALL : FLOOR;
        }
    }

    map[0][0] = FLOOR;
    map[HEIGHT - 1][WIDTH - 1] = FLOOR;
}

void generate_enemies(char map[HEIGHT][WIDTH]) {
    int count = 0;
    while (count < 3) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (map[y][x]!= FLOOR);

        map[y][x] = ENEMY;
        ++count;
    }
}

int main() {
    srand(time(NULL));

    char map[HEIGHT][WIDTH];
    generate_map(map);
    generate_enemies(map);

    printf("Map:\n");
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }

    return 0;
}