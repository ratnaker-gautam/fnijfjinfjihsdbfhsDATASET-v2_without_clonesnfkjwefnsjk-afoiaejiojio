//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 10)

typedef struct cell {
    int x;
    int y;
    int alive;
} cell_t;

cell_t cells[WINDOW_WIDTH * WINDOW_HEIGHT];

void init_cells() {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            cells[i * WINDOW_HEIGHT + j].x = i * CELL_SIZE;
            cells[i * WINDOW_HEIGHT + j].y = j * CELL_SIZE;
            cells[i * WINDOW_HEIGHT + j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

void draw_cells() {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i * WINDOW_HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

void update_cells() {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            int alive_neighbors = 0;
            int dead_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) {
                        continue;
                    }
                    int x = cells[i * WINDOW_HEIGHT + j].x + k * CELL_SIZE;
                    int y = cells[i * WINDOW_HEIGHT + j].y + l * CELL_SIZE;
                    if (x >= 0 && x < WINDOW_WIDTH && y >= 0 && y < WINDOW_HEIGHT) {
                        if (cells[x + y * WINDOW_WIDTH].alive) {
                            alive_neighbors++;
                        } else {
                            dead_neighbors++;
                        }
                    }
                }
            }
            cells[i * WINDOW_HEIGHT + j].alive = (alive_neighbors > dead_neighbors) ? 1 : 0;
        }
    }
}

int main() {
    init_cells();
    draw_cells();
    update_cells();
    draw_cells();
    return 0;
}