//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ROOMS 30
#define MAX_MONSTERS 20
#define MAX_ITEMS 20
#define MAX_PLAYERS 1
#define MAX_MESSAGES 10

enum {
    TILE_WALL = '#',
    TILE_FLOOR = '.',
    TILE_DOOR = '+',
    TILE_PLAYER = '@',
    TILE_MONSTER = 'M',
    TILE_ITEM = '$'
};

struct {
    int x, y;
} player;

void init_player() {
    player.x = rand() % WIDTH;
    player.y = rand() % HEIGHT;
}

void draw_map(char map[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char map[HEIGHT][WIDTH];
    memset(map, TILE_WALL, sizeof(map));

    init_player();
    map[player.y][player.x] = TILE_FLOOR;

    int num_rooms = rand() % MAX_ROOMS + 1;
    for (int i = 0; i < num_rooms; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int w = rand() % (WIDTH / 2) + 1;
        int h = rand() % (HEIGHT / 2) + 1;

        for (int j = 0; j < h; j++) {
            for (int k = 0; k < w; k++) {
                if (x + k < WIDTH && y + j < HEIGHT) {
                    map[y + j][x + k] = TILE_FLOOR;
                }
            }
        }
    }

    int num_monsters = rand() % MAX_MONSTERS + 1;
    for (int i = 0; i < num_monsters; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        while (map[y][x]!= TILE_FLOOR) {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }

        map[y][x] = TILE_MONSTER;
    }

    int num_items = rand() % MAX_ITEMS + 1;
    for (int i = 0; i < num_items; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        while (map[y][x]!= TILE_FLOOR) {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }

        map[y][x] = TILE_ITEM;
    }

    draw_map(map);

    return 0;
}