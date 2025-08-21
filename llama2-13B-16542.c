//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
} cell_t;

cell_t cells[WINDOW_WIDTH * WINDOW_HEIGHT];

void init_cells() {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            cells[i * WINDOW_HEIGHT + j].x = i % 2 == 0 ? 0 : 1;
            cells[i * WINDOW_HEIGHT + j].y = j % 2 == 0 ? 0 : 1;
        }
    }
}

void draw_cells() {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i * WINDOW_HEIGHT + j].x == 1) {
                printf("   ");
            } else {
                printf("_   ");
            }
            if (cells[i * WINDOW_HEIGHT + j].y == 1) {
                printf("   ");
            } else {
                printf("_   ");
            }
        }
        printf("\n");
    }
}

void update_cells() {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i * WINDOW_HEIGHT + j].x == 1 && cells[i * WINDOW_HEIGHT + j].y == 1) {
                cells[i * WINDOW_HEIGHT + j].x = 0;
                cells[i * WINDOW_HEIGHT + j].y = 0;
            } else if (cells[i * WINDOW_HEIGHT + j].x == 0 && cells[i * WINDOW_HEIGHT + j].y == 1) {
                cells[i * WINDOW_HEIGHT + j].x = 1;
                cells[i * WINDOW_HEIGHT + j].y = 0;
            } else if (cells[i * WINDOW_HEIGHT + j].x == 1 && cells[i * WINDOW_HEIGHT + j].y == 0) {
                cells[i * WINDOW_HEIGHT + j].x = 0;
                cells[i * WINDOW_HEIGHT + j].y = 1;
            }
        }
    }
}

int main() {
    init_cells();
    draw_cells();

    for (int i = 0; i < 100; i++) {
        update_cells();
        draw_cells();
    }

    return 0;
}