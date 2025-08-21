//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 50

enum {
    TILE_WALL = '#',
    TILE_FLOOR = '.',
    TILE_DOOR = '+'
};

struct room {
    int x, y;
    int width, height;
};

void generate_map(char map[HEIGHT][WIDTH], int num_rooms) {
    int i, j, k;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map[i][j] = TILE_WALL;
        }
    }

    for (i = 0; i < num_rooms; i++) {
        struct room room = {0};

        room.x = rand() % HEIGHT;
        room.y = rand() % WIDTH;
        room.width = rand() % (WIDTH / 2) + 3;
        room.height = rand() % (HEIGHT / 2) + 3;

        for (k = room.y; k < room.y + room.height; k++) {
            for (j = room.x; j < room.x + room.width; j++) {
                map[k][j] = TILE_FLOOR;
            }
        }
    }
}

void print_map(char map[HEIGHT][WIDTH]) {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char map[HEIGHT][WIDTH];
    int num_rooms = rand() % MAX_ROOMS + 5;

    generate_map(map, num_rooms);
    print_map(map);

    return 0;
}