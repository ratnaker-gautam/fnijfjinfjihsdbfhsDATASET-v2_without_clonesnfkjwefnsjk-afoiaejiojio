//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define TILE_SIZE 8

typedef enum {
    WALL = '#',
    FLOOR = '.',
    PLAYER = '@',
    ENEMY = 'E',
    ITEM = '$'
} TileType;

void generate_map(TileType map[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            map[i][j] = WALL;
        }
    }

    int num_rooms = rand() % 5 + 3;
    int room_size = (WIDTH - 2) / num_rooms;
    int start_x = rand() % (WIDTH - room_size) + 1;
    int start_y = rand() % (HEIGHT - room_size) + 1;

    for (i = start_x; i < start_x + room_size; ++i) {
        for (j = start_y; j < start_y + room_size; ++j) {
            map[j][i] = FLOOR;
        }
    }

    for (i = 0; i < num_rooms - 1; ++i) {
        int x = rand() % (WIDTH - room_size) + 1;
        int y = rand() % (HEIGHT - room_size) + 1;

        int size = rand() % (room_size - 2) + 2;
        int dx = rand() % 2 == 0? 0 : 1;
        int dy = rand() % 2 == 0? 0 : 1;

        for (int k = 0; k < size; ++k) {
            map[y + k][x + k * dx] = FLOOR;
        }
    }
}

void print_map(TileType map[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    TileType map[HEIGHT][WIDTH];
    generate_map(map);
    print_map(map);

    return 0;
}