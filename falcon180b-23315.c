//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 50
#define MAP_HEIGHT 50
#define NUM_ROOMS 10
#define ROOM_MIN_SIZE 5
#define ROOM_MAX_SIZE 10
#define WALL_CH '#'
#define FLOOR_CH '.'

enum {
    TILE_WALL = 1,
    TILE_FLOOR = 2
};

struct room {
    int x;
    int y;
    int width;
    int height;
};

void generate_map(char map[MAP_HEIGHT][MAP_WIDTH], int num_rooms) {
    int i, j;
    for (i = 0; i < MAP_HEIGHT; i++) {
        for (j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = WALL_CH;
        }
    }

    int room_size = (ROOM_MAX_SIZE - ROOM_MIN_SIZE) / 2 + ROOM_MIN_SIZE;
    for (i = 0; i < num_rooms; i++) {
        struct room r = {
           .x = rand() % (MAP_WIDTH - room_size),
           .y = rand() % (MAP_HEIGHT - room_size),
           .width = room_size,
           .height = room_size
        };
        int k, l;
        for (k = r.x; k < r.x + r.width; k++) {
            for (l = r.y; l < r.y + r.height; l++) {
                map[l][k] = FLOOR_CH;
            }
        }
    }
}

void print_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    int i, j;
    for (i = 0; i < MAP_HEIGHT; i++) {
        for (j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char map[MAP_HEIGHT][MAP_WIDTH];
    generate_map(map, NUM_ROOMS);

    print_map(map);

    return 0;
}