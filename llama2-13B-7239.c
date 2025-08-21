//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10

typedef struct cell {
    int x;
    int y;
    int state;
} cell_t;

cell_t cells[CELL_WIDTH][CELL_HEIGHT];

void init_cells(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            cells[i][j].x = i * CELL_WIDTH / 10;
            cells[i][j].y = j * CELL_HEIGHT / 10;
            cells[i][j].state = (i % 2 == 0) ? 1 : 0;
        }
    }
}

void draw_cells(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (cells[i][j].state == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_cells(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (cells[i][j].state == 1) {
                if (cells[i][j].x < CELL_WIDTH / 2) {
                    cells[i][j].state = (cells[i][j].x + 1) % 2;
                } else {
                    cells[i][j].state = (cells[i][j].x - 1) % 2;
                }
            }
        }
    }
}

int main(void) {
    init_cells();
    draw_cells();

    for (int i = 0; i < 100; i++) {
        update_cells();
        draw_cells();
    }

    return 0;
}