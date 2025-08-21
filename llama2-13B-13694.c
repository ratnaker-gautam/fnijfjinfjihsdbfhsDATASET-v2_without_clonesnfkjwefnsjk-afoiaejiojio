//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
    int alive;
} Cell;

typedef struct {
    Cell cells[WIDTH * HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid->cells[i * HEIGHT + j].x = i;
            grid->cells[i * HEIGHT + j].y = j;
            grid->cells[i * HEIGHT + j].alive = (i % 2 == 0) && (j % 2 == 0);
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->cells[i * HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void updateGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->cells[i * HEIGHT + j].alive) {
                if (i % 2 == 0 && j % 2 == 0) {
                    grid->cells[i * HEIGHT + j].alive = 0;
                } else if (i % 2 == 1 && j % 2 == 1) {
                    grid->cells[i * HEIGHT + j].alive = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);
    drawGrid(&grid);
    for (int i = 0; i < 100; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
    }
    return 0;
}