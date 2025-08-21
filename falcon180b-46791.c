//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAP_WIDTH 10
#define MAP_HEIGHT 5
#define MAX_MONSTERS 10
#define MAX_ITEMS 20
#define PLAYER_START_X 1
#define PLAYER_START_Y 1
#define PLAYER_CHAR '@'
#define WALL_CHAR '#'
#define FLOOR_CHAR '.'
#define DOOR_CHAR '+'
#define ITEM_CHAR '*'
#define MONSTER_CHAR 'M'

enum {
    FLOOR,
    WALL,
    DOOR,
    ITEM,
    MONSTER,
};

struct cell {
    int x, y;
    int type;
};

void generate_map(struct cell map[MAP_HEIGHT][MAP_WIDTH]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAP_HEIGHT; i++) {
        for (j = 0; j < MAP_WIDTH; j++) {
            map[i][j].type = WALL;
        }
    }
    map[0][0] = (struct cell) { 0, 0, FLOOR };
    map[MAP_HEIGHT - 1][MAP_WIDTH - 1] = (struct cell) { MAP_WIDTH - 1, MAP_HEIGHT - 1, FLOOR };
    int num_doors = rand() % 3 + 1;
    for (i = 0; i < num_doors; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        map[y][x] = (struct cell) { x, y, DOOR };
    }
    int num_items = rand() % 6 + 1;
    for (i = 0; i < num_items; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        map[y][x] = (struct cell) { x, y, ITEM };
    }
    int num_monsters = rand() % MAX_MONSTERS + 1;
    for (i = 0; i < num_monsters; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        map[y][x] = (struct cell) { x, y, MONSTER };
    }
}

void print_map(struct cell map[MAP_HEIGHT][MAP_WIDTH]) {
    int i, j;
    for (i = 0; i < MAP_HEIGHT; i++) {
        for (j = 0; j < MAP_WIDTH; j++) {
            switch (map[i][j].type) {
                case FLOOR:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case DOOR:
                    printf("+");
                    break;
                case ITEM:
                    printf("*");
                    break;
                case MONSTER:
                    printf("M");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    struct cell map[MAP_HEIGHT][MAP_WIDTH];
    generate_map(map);
    print_map(map);
    return 0;
}