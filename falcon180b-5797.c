//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAP_SIZE (WIDTH * HEIGHT)
#define MAX_ENEMIES 20
#define MAX_ITEMS 50

enum {
    TILE_WALL = '#',
    TILE_FLOOR = '.',
    TILE_DOOR = '+',
    TILE_ENEMY = 'E',
    TILE_ITEM = '!'
};

struct enemy {
    int x, y;
    int health;
};

struct item {
    int x, y;
    int type;
};

void init_map(char map[MAP_SIZE]) {
    for (int i = 0; i < MAP_SIZE; ++i) {
        map[i] = TILE_WALL;
    }
}

void generate_map(char map[MAP_SIZE]) {
    int start_x = rand() % WIDTH;
    int start_y = rand() % HEIGHT;

    map[start_x + start_y * WIDTH] = TILE_FLOOR;

    for (int i = 0; i < MAX_ENEMIES; ++i) {
        struct enemy enemy = { 0, 0, 10 };
        place_enemy(&enemy, map);
    }

    for (int i = 0; i < MAX_ITEMS; ++i) {
        struct item item = { 0, 0, rand() % 3 };
        place_item(&item, map);
    }
}

void place_enemy(struct enemy *enemy, char map[MAP_SIZE]) {
    int tries = 0;

    while (tries < 100) {
        enemy->x = rand() % WIDTH;
        enemy->y = rand() % HEIGHT;

        if (map[enemy->y * WIDTH + enemy->x] == TILE_FLOOR) {
            map[enemy->y * WIDTH + enemy->x] = TILE_ENEMY;
            return;
        }

        ++tries;
    }
}

void place_item(struct item *item, char map[MAP_SIZE]) {
    int tries = 0;

    while (tries < 100) {
        item->x = rand() % WIDTH;
        item->y = rand() % HEIGHT;

        if (map[item->y * WIDTH + item->x] == TILE_FLOOR) {
            map[item->y * WIDTH + item->x] = TILE_ITEM + item->type;
            return;
        }

        ++tries;
    }
}

void print_map(const char map[MAP_SIZE]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%c", map[y * WIDTH + x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char map[MAP_SIZE];
    init_map(map);
    generate_map(map);

    print_map(map);

    return 0;
}