//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[GRID_SIZE][GRID_SIZE];
} Grid;

void initGrid(Grid *g) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            g->cells[i][j].x = i % 2 == 0 ? 1 : 0;
            g->cells[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void updateGrid(Grid *g) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (g->cells[i][j].x && g->cells[i][j].y) {
                g->cells[i][j].x = (g->cells[i][j].x == 1) ? 0 : 1;
                g->cells[i][j].y = (g->cells[i][j].y == 1) ? 0 : 1;
            }
        }
    }
}

void drawGrid(Grid *g) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (g->cells[i][j].x == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Grid g;
    initGrid(&g);

    for (int i = 0; i < 100; i++) {
        updateGrid(&g);
        drawGrid(&g);
        printf("Generation %d\n", i);
    }

    return 0;
}