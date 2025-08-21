//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

cell_t cells[WIDTH * HEIGHT];

void init_cells(void) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            cells[i * HEIGHT + j].x = i * 10;
            cells[i * HEIGHT + j].y = j * 10;
            cells[i * HEIGHT + j].alive = 1;
        }
    }
}

void draw_cells(void) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (cells[i * HEIGHT + j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void update_cells(void) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (cells[i * HEIGHT + j].alive) {
                if (i == (WIDTH - 1) / 2 && j == (HEIGHT - 1) / 2) {
                    cells[i * HEIGHT + j].alive = 0;
                } else if (i == 0 || i == WIDTH - 1 || j == 0 || j == HEIGHT - 1) {
                    cells[i * HEIGHT + j].alive = 1;
                } else {
                    cells[i * HEIGHT + j].alive = cells[i * HEIGHT + j].alive == 1 ? 0 : 1;
                }
            }
        }
    }
}

int main(void) {
    srand(time(NULL));
    init_cells();

    while (1) {
        update_cells();
        draw_cells();
        sleep(1);
    }

    return 0;
}