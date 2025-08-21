//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GRID_SIZE (CELL_WIDTH * CELL_HEIGHT)

typedef struct {
    int x;
    int y;
} cell_t;

cell_t cells[GRID_SIZE];

void init_grid(void) {
    int i, j;

    for (i = 0; i < CELL_HEIGHT; i++) {
        for (j = 0; j < CELL_WIDTH; j++) {
            cells[i * CELL_WIDTH + j].x = j;
            cells[i * CELL_WIDTH + j].y = i;
        }
    }
}

void draw_grid(void) {
    int i, j;

    for (i = 0; i < CELL_HEIGHT; i++) {
        for (j = 0; j < CELL_WIDTH; j++) {
            printf("|%d%c%d|", cells[i * CELL_WIDTH + j].x + 1,
                   cells[i * CELL_WIDTH + j].y + 1,
                   cells[i * CELL_WIDTH + j].x + cells[i * CELL_WIDTH + j].y);
        }
        printf("\n");
    }
}

void update_grid(void) {
    int i, j, alive_neighbors = 0;

    for (i = 0; i < CELL_HEIGHT; i++) {
        for (j = 0; j < CELL_WIDTH; j++) {
            if (cells[i * CELL_WIDTH + j].x > 0 && cells[i * CELL_WIDTH + j].y > 0) {
                alive_neighbors += (cells[i * CELL_WIDTH + j].x - 1 >= 0) +
                                   (cells[i * CELL_WIDTH + j].x + 1 < CELL_WIDTH) +
                                   (cells[i * CELL_WIDTH + j].y - 1 >= 0) +
                                   (cells[i * CELL_WIDTH + j].y + 1 < CELL_HEIGHT);
            }
        }
    }

    for (i = 0; i < GRID_SIZE; i++) {
        if (cells[i].x > 0 && cells[i].y > 0) {
            if (alive_neighbors >= 2 && alive_neighbors <= 3) {
                cells[i].x += cells[i].y;
            } else if (alive_neighbors == 0 || alive_neighbors > 3) {
                cells[i].x = 0;
            }
        }
    }
}

int main(void) {
    srand(time(NULL));

    init_grid();

    while (1) {
        update_grid();
        draw_grid();
        sleep(1);
    }

    return 0;
}