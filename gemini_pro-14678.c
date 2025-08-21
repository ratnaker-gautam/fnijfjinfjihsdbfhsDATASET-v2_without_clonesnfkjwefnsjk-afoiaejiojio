//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char tile;
    int passable;
} Tile;

Tile map[MAP_HEIGHT][MAP_WIDTH];

void generate_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                map[i][j].tile = '#';
                map[i][j].passable = 0;
            } else {
                map[i][j].tile = '.';
                map[i][j].passable = 1;
            }
        }
    }
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j].tile);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_map();
    print_map();

    return 0;
}