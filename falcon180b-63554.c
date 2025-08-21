//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define NUM_ROOMS 10

enum {
    WALL = '#',
    FLOOR = '.',
    DOOR = '+'
};

void generate_map(char map[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            map[y][x] = WALL;
        }
    }

    int num_doors = 0;
    while (num_doors < NUM_ROOMS) {
        int door_x, door_y;
        do {
            door_x = rand() % WIDTH;
            door_y = rand() % HEIGHT;
        } while (map[door_y][door_x]!= WALL);

        map[door_y][door_x] = DOOR;
        ++num_doors;
    }
}

void print_map(const char map[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char map[HEIGHT][WIDTH];
    generate_map(map);
    print_map(map);

    return 0;
}