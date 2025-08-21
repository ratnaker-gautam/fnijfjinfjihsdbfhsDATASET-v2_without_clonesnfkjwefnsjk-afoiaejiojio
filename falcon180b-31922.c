//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAP_SIZE (WIDTH * HEIGHT)

enum Tile {
    WALL,
    FLOOR,
    EXIT
};

void generate_map(char map[MAP_SIZE]) {
    int x, y;

    srand(time(NULL));

    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            map[y * WIDTH + x] = rand() % 2? WALL : FLOOR;
        }
    }

    map[0] = EXIT;
    map[HEIGHT - 1] = EXIT;
    map[WIDTH - 1] = EXIT;
    map[HEIGHT - 1 * WIDTH - 1] = EXIT;
}

void print_map(const char map[MAP_SIZE]) {
    int x, y;

    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            switch (map[y * WIDTH + x]) {
                case WALL:
                    printf("#");
                    break;
                case FLOOR:
                    printf(".");
                    break;
                case EXIT:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    char map[MAP_SIZE];

    generate_map(map);
    print_map(map);

    return 0;
}