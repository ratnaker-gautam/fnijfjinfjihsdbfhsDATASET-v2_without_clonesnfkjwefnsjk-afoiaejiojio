//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GENERATIONS 100

typedef struct cell {
    int x;
    int y;
    int alive;
} cell_t;

cell_t cells[CELL_WIDTH * CELL_HEIGHT];

void init_cells(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            cells[i * CELL_HEIGHT + j].x = i * CELL_WIDTH / 10;
            cells[i * CELL_HEIGHT + j].y = j * CELL_WIDTH / 10;
            cells[i * CELL_HEIGHT + j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

void update_cells(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (cells[i * CELL_HEIGHT + j].alive) {
                if (check_neighbors(i, j) > 2) {
                    cells[i * CELL_HEIGHT + j].alive = 0;
                } else if (check_neighbors(i, j) < 3) {
                    cells[i * CELL_HEIGHT + j].alive = 1;
                }
            }
        }
    }
}

int check_neighbors(int x, int y) {
    int count = 0;

    if (x - 1 >= 0 && cells[x - 1 * CELL_HEIGHT + y].alive) count++;
    if (x + 1 < CELL_WIDTH && cells[x + 1 * CELL_HEIGHT + y].alive) count++;
    if (y - 1 >= 0 && cells[x * CELL_HEIGHT + y - 1].alive) count++;
    if (y + 1 < CELL_HEIGHT && cells[x * CELL_HEIGHT + y + 1].alive) count++;

    return count;
}

void draw_cells(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (cells[i * CELL_HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    init_cells();

    for (int i = 0; i < GENERATIONS; i++) {
        update_cells();
        draw_cells();
        printf("Generation %d\n", i + 1);
    }

    return 0;
}