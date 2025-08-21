//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 1024
#define HEIGHT 1024

typedef struct {
    int x;
    int y;
    int state;
} cell_t;

cell_t cells[WIDTH * HEIGHT];

void init_cells(void) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            cells[i * HEIGHT + j].x = i;
            cells[i * HEIGHT + j].y = j;
            cells[i * HEIGHT + j].state = (i % 2 == 0) ? 1 : 0;
        }
    }
}

void draw_cells(void) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (cells[i * HEIGHT + j].state == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_cells(void) {
    int i, j, next_state;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            next_state = cells[i * HEIGHT + j].state;
            if (next_state == 1) {
                if (((i + 1) % WIDTH) == 0) {
                    next_state = 0;
                } else if (((j + 1) % HEIGHT) == 0) {
                    next_state = 1;
                } else {
                    next_state = cells[(i + 1) * HEIGHT + j].state;
                }
            } else {
                if (((i - 1) % WIDTH) == WIDTH - 1) {
                    next_state = 1;
                } else if (((j - 1) % HEIGHT) == HEIGHT - 1) {
                    next_state = 0;
                } else {
                    next_state = cells[(i - 1) * HEIGHT + j].state;
                }
            }
            cells[i * HEIGHT + j].state = next_state;
        }
    }
}

int main(void) {
    init_cells();
    draw_cells();
    update_cells();
    draw_cells();
    return 0;
}