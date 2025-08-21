//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[WIDTH * HEIGHT];
} Grid;

void initGrid(Grid *g) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            g->cells[i * HEIGHT + j].x = i;
            g->cells[i * HEIGHT + j].y = j;
        }
    }
}

void updateGrid(Grid *g) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int aliveNeighbors = 0;
            if (i - 1 >= 0 && g->cells[i - 1 * HEIGHT + j].x == i) aliveNeighbors++;
            if (i + 1 < WIDTH && g->cells[i + 1 * HEIGHT + j].x == i) aliveNeighbors++;
            if (j - 1 >= 0 && g->cells[i * HEIGHT + j - 1].y == j) aliveNeighbors++;
            if (j + 1 < HEIGHT && g->cells[i * HEIGHT + j + 1].y == j) aliveNeighbors++;

            if (g->cells[i * HEIGHT + j].x == 1 && aliveNeighbors < 2) {
                g->cells[i * HEIGHT + j].x = 0;
            } else if (g->cells[i * HEIGHT + j].x == 0 && aliveNeighbors >= 2) {
                g->cells[i * HEIGHT + j].x = 1;
            }
        }
    }
}

void drawGrid(Grid *g) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (g->cells[i * HEIGHT + j].x == 1) {
                printf("👀 ");
            } else {
                printf("💔 ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Grid grid;
    initGrid(&grid);

    for (int i = 0; i < 1000; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
    }

    return 0;
}