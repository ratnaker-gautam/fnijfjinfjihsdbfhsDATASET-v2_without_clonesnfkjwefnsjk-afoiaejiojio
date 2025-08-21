//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_ROOMS 100
#define MAX_ITEMS 50

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

Tile wall = { '#', 0 };
Tile floor = { '.', 0 };
Tile door = { '+', 0 };

void initMap(Tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            map[i][j] = wall;
        }
    }
}

void printMap(const Tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

void generateRooms(Tile map[HEIGHT][WIDTH]) {
    srand(time(NULL));
    int numRooms = rand() % MAX_ROOMS + 1;
    for (int i = 0; i < numRooms; ++i) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int w = rand() % 10 + 4;
        int h = rand() % 10 + 4;
        for (int j = 0; j < h; ++j) {
            for (int k = 0; k < w; ++k) {
                map[y + j][x + k] = floor;
            }
        }
        map[y][x] = door;
    }
}

void generateItems(Tile map[HEIGHT][WIDTH]) {
    srand(time(NULL));
    int numItems = rand() % MAX_ITEMS + 1;
    for (int i = 0; i < numItems; ++i) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        map[y][x] = floor;
    }
}

int main() {
    Tile map[HEIGHT][WIDTH];
    initMap(map);
    generateRooms(map);
    generateItems(map);

    printMap(map);

    return 0;
}