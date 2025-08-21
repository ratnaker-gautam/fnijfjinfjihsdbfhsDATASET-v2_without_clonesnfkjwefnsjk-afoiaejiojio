//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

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
    int i, j, nextAlive;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            nextAlive = 0;
            if (grid->cells[i * HEIGHT + j].alive) {
                nextAlive = (i % 2 == 0) && (j % 2 == 0);
            }
            grid->cells[i * HEIGHT + j].alive = nextAlive;
        }
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);

    while (1) {
        drawGrid(&grid);
        updateGrid(&grid);

        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}