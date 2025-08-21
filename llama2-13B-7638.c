//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GRID_SIZE (CELL_WIDTH * CELL_HEIGHT)

typedef struct cell {
    int x;
    int y;
    char alive;
} cell_t;

cell_t cells[GRID_SIZE];

void init_grid(void) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            cells[i * CELL_WIDTH + j].x = i * CELL_WIDTH;
            cells[i * CELL_WIDTH + j].y = j * CELL_HEIGHT;
            cells[i * CELL_WIDTH + j].alive = (i % 2 == 0) && (j % 2 == 0);
        }
    }
}

void update_grid(void) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (cells[i * CELL_WIDTH + j].alive) {
                if (check_neighbors(i, j)) {
                    cells[i * CELL_WIDTH + j].alive = 1 - cells[i * CELL_WIDTH + j].alive;
                }
            }
        }
    }
}

int check_neighbors(int x, int y) {
    int count = 0;

    if (x - 1 >= 0 && cells[x - 1 * CELL_WIDTH + y].alive) count++;
    if (x + 1 < GRID_SIZE && cells[x + 1 * CELL_WIDTH + y].alive) count++;
    if (y - 1 >= 0 && cells[x * CELL_WIDTH + y - 1].alive) count++;
    if (y + 1 < GRID_SIZE && cells[x * CELL_WIDTH + y + 1].alive) count++;

    return count >= 2 && count <= 3;
}

void draw_grid(void) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (cells[i * CELL_WIDTH + j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < 100; i++) {
        update_grid();
        draw_grid();
    }

    return 0;
}