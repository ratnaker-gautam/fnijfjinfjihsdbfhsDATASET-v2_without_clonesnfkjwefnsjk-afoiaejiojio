//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAP_SIZE (WIDTH * HEIGHT)

enum tile_type {
    TILE_EMPTY = 0,
    TILE_WALL = '#',
    TILE_PLAYER = '@',
    TILE_ENEMY = 'E',
    TILE_ITEM = '$'
};

struct tile {
    enum tile_type type;
    int x, y;
};

void init_map(struct tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            map[i][j].type = TILE_EMPTY;
        }
    }
}

void draw_map(const struct tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", map[i][j].type);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    struct tile map[HEIGHT][WIDTH];
    init_map(map);

    int player_x = 0, player_y = 0;
    map[player_y][player_x].type = TILE_PLAYER;

    int enemy_x = rand() % WIDTH, enemy_y = rand() % HEIGHT;
    while (map[enemy_y][enemy_x].type!= TILE_EMPTY) {
        enemy_x = rand() % WIDTH;
        enemy_y = rand() % HEIGHT;
    }
    map[enemy_y][enemy_x].type = TILE_ENEMY;

    int item_x = rand() % WIDTH, item_y = rand() % HEIGHT;
    while (map[item_y][item_x].type!= TILE_EMPTY) {
        item_x = rand() % WIDTH;
        item_y = rand() % HEIGHT;
    }
    map[item_y][item_x].type = TILE_ITEM;

    draw_map(map);

    return 0;
}