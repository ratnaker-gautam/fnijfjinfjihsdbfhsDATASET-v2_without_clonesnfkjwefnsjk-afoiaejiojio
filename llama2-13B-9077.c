//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
} cell_t;

cell_t cells[WINDOW_WIDTH * WINDOW_HEIGHT];

void init_cells(void) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            cells[i * WINDOW_HEIGHT + j].x = i % 2 == 0 ? 1 : 0;
            cells[i * WINDOW_HEIGHT + j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void draw_cells(void) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i * WINDOW_HEIGHT + j].x == 1) {
                printf("X ");
            } else {
                printf("O ");
            }
        }
        printf("\n");
    }
}

void update_cells(void) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i * WINDOW_HEIGHT + j].x == 1) {
                cells[i * WINDOW_HEIGHT + j].x = cells[i * WINDOW_HEIGHT + j].x == 1 && cells[i * WINDOW_HEIGHT + j - 1].x == 1 ? 0 : 1;
            } else {
                cells[i * WINDOW_HEIGHT + j].x = cells[i * WINDOW_HEIGHT + j].x == 0 && cells[i * WINDOW_HEIGHT + j + 1].x == 0 ? 1 : 0;
            }
        }
    }
}

int main(void) {
    srand(time(NULL));
    init_cells();

    for (int i = 0; i < 100; i++) {
        update_cells();
        draw_cells();
        printf("Generation %d\n", i + 1);
    }

    return 0;
}