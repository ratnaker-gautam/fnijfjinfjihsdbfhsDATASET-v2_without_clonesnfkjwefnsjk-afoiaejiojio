//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct cell {
    int state; /* 0 = dead, 1 = alive */
    int x;
    int y;
} cell_t;

cell_t cells[GRID_SIZE][GRID_SIZE];

void init_grid(void) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            cells[i][j].state = (rand() % 2) ? 1 : 0;
            cells[i][j].x = i * CELL_SIZE;
            cells[i][j].y = j * CELL_SIZE;
        }
    }
}

void update_grid(void) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (cells[i][j].state) {
                if (((i + cells[i][j].x) >= 0) && (i + cells[i][j].x) < GRID_SIZE &&
                        ((j + cells[i][j].y) >= 0) && (j + cells[i][j].y) < GRID_SIZE) {
                    if (cells[i + cells[i][j].x][j + cells[i][j].y].state) {
                        cells[i][j].state = 1 - cells[i][j].state;
                    }
                }
            }
        }
    }
}

void draw_grid(void) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (cells[i][j].state) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < 1000; i++) {
        update_grid();
        draw_grid();
        sleep(1);
    }

    return 0;
}