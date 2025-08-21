//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50

enum TileType {
    TILE_WALL = '#',
    TILE_FLOOR = '.',
    TILE_DOOR = '+',
    TILE_ENEMY = 'E',
    TILE_ITEM = '$'
};

struct Tile {
    enum TileType type;
    int x, y;
};

void initMap(struct Tile map[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j].type = TILE_WALL;
        }
    }
    map[0][0].type = TILE_FLOOR;
    map[ROWS - 1][COLS - 1].type = TILE_FLOOR;
}

void generateMap(struct Tile map[ROWS][COLS]) {
    int count = 0;
    while (count < ROWS * COLS / 2) {
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (map[x][y].type == TILE_WALL) {
            map[x][y].type = TILE_FLOOR;
            count++;
        }
    }
}

void printMap(struct Tile map[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j].type);
        }
        printf("\n");
    }
}

int main() {
    struct Tile map[ROWS][COLS];
    initMap(map);
    generateMap(map);
    printMap(map);
    return 0;
}