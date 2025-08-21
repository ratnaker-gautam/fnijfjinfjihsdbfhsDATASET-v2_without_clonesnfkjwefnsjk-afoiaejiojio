//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define NUM_ROOMS 10

typedef struct {
    int x, y;
    char symbol;
} Tile;

Tile map[HEIGHT][WIDTH];

void generateMap() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map[i][j].symbol = '.';
        }
    }

    for (i = 0; i < NUM_ROOMS; i++) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (map[y][x].symbol!= '.');

        map[y][x].symbol = 'R';
    }
}

void printMap() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generateMap();
    printMap();

    return 0;
}