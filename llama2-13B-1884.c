//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define CELL_COLORS 8

typedef struct {
    int x;
    int y;
    int color;
} cell_t;

cell_t cells[CELL_WIDTH * CELL_HEIGHT];

void init_cells(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            cells[i * CELL_WIDTH + j].x = i * CELL_WIDTH / 2;
            cells[i * CELL_WIDTH + j].y = j * CELL_HEIGHT / 2;
            cells[i * CELL_WIDTH + j].color = (rand() % CELL_COLORS) + 1;
        }
    }
}

void update_cells(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            int alive_neighbors = 0;

            // Count the number of alive neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) continue;
                    if (cells[(i + k) * CELL_WIDTH + j + l].color == 1) {
                        alive_neighbors++;
                    }
                }
            }

            // Apply the Game of Life rules
            if (cells[i * CELL_WIDTH + j].color == 1 && alive_neighbors < 2) {
                cells[i * CELL_WIDTH + j].color = 0;
            } else if (cells[i * CELL_WIDTH + j].color == 0 && alive_neighbors >= 2 && alive_neighbors < 3) {
                cells[i * CELL_WIDTH + j].color = 1;
            } else {
                cells[i * CELL_WIDTH + j].color = cells[i * CELL_WIDTH + j].color;
            }
        }
    }
}

void draw_cells(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            printf("{%d, %d} %d", cells[i * CELL_WIDTH + j].x, cells[i * CELL_WIDTH + j].y, cells[i * CELL_WIDTH + j].color);
            printf(" ");
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));

    init_cells();

    for (int i = 0; i < 100; i++) {
        update_cells();
        draw_cells();
        sleep(1);
    }

    return 0;
}