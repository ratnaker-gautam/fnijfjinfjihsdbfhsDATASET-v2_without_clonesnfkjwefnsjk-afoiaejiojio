//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 5
#define BLOCK_SIZE 2

typedef struct Cell {
    int x;
    int y;
    int state;
} Cell;

Cell cells[MAP_SIZE][MAP_SIZE];

void initMap() {
    for (int x = 0; x < MAP_SIZE; x++) {
        for (int y = 0; y < MAP_SIZE; y++) {
            cells[x][y].x = x;
            cells[x][y].y = y;
            cells[x][y].state = 0;
        }
    }
}

void drawMap() {
    for (int x = 0; x < MAP_SIZE; x++) {
        for (int y = 0; y < MAP_SIZE; y++) {
            switch (cells[x][y].state) {
                case 0:
                    printf(" ");
                    break;
                case 1:
                    printf("#");
                    break;
                case 2:
                    printf("$");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    initMap();

    // Place some blocks
    cells[2][2].state = 1;
    cells[3][2].state = 1;
    cells[2][3].state = 1;

    // Place a dollar
    cells[1][1].state = 2;

    drawMap();

    return 0;
}