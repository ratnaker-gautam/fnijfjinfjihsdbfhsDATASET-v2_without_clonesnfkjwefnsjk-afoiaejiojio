//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 20
#define MAX_HEIGHT 20

typedef struct Cell {
    int x;
    int y;
    int state;
} Cell;

Cell cells[MAX_WIDTH][MAX_HEIGHT];

void initialize() {
    for (int x = 0; x < MAX_WIDTH; x++) {
        for (int y = 0; y < MAX_HEIGHT; y++) {
            cells[x][y].x = x;
            cells[x][y].y = y;
            cells[x][y].state = 0;
        }
    }
}

void simulate() {
    int num_active_cells = 0;
    for (int x = 0; x < MAX_WIDTH; x++) {
        for (int y = 0; y < MAX_HEIGHT; y++) {
            if (cells[x][y].state == 1) {
                num_active_cells++;
            }
        }
    }

    if (num_active_cells > 0) {
        int rand_x = rand() % MAX_WIDTH;
        int rand_y = rand() % MAX_HEIGHT;

        cells[rand_x][rand_y].state = 1;
    }
}

int main() {
    initialize();
    for (int i = 0; i < 1000; i++) {
        simulate();
    }

    return 0;
}