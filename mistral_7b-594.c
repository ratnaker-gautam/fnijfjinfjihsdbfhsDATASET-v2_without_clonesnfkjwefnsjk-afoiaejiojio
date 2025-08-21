//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 10
#define WALL '#'
#define PATH ' '
#define PLAYER '@'

int map[HEIGHT][WIDTH];

void generate_map() {
    int x, y, r, dx = 1, dy = 1;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            map[y][x] = WALL;
        }
    }

    srand(time(NULL));

    map[HEIGHT / 2][WIDTH / 2] = PLAYER;

    for (r = 1; r < 3; r++) {
        for (y = 0; y < HEIGHT; y++) {
            for (x = 0; x < WIDTH; x++) {
                if (map[y][x] == WALL) {
                    if (rand() % 3 == 0) {
                        map[y + dy][x + dx] = PATH;
                        map[y][x] = PATH;
                        dx += (rand() % 3 - 1) > 0 ? 1 : -1;
                        dy += (rand() % 3 - 1) > 0 ? 1 : -1;
                    }
                }
            }
            dx = 1;
            dy = 1;
        }
        dx = 1;
        dy = 1;
    }
}

void print_map() {
    int y, x;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    generate_map();
    print_map();

    return 0;
}