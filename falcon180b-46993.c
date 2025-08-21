//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 11
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 7

enum {
    WALL = '#',
    FLOOR = '.',
    DOOR = '+'
};

void init_map(char map[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            map[y][x] = WALL;
        }
    }
}

void generate_room(int x, int y, int width, int height, char map[HEIGHT][WIDTH]) {
    for (int i = x; i < x + width; ++i) {
        for (int j = y; j < y + height; ++j) {
            map[j][i] = FLOOR;
        }
    }
}

void generate_door(int x, int y, char map[HEIGHT][WIDTH]) {
    map[y][x] = DOOR;
}

void generate_dungeon(char map[HEIGHT][WIDTH]) {
    srand(time(NULL));

    for (int i = 0; i < 20; ++i) {
        int x = rand() % (WIDTH - ROOM_MIN_SIZE) + ROOM_MIN_SIZE;
        int y = rand() % (HEIGHT - ROOM_MIN_SIZE) + ROOM_MIN_SIZE;
        int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;

        generate_room(x, y, width, height, map);
    }
}

void print_map(const char map[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

int main() {
    char map[HEIGHT][WIDTH];

    init_map(map);
    generate_dungeon(map);

    print_map(map);

    return 0;
}