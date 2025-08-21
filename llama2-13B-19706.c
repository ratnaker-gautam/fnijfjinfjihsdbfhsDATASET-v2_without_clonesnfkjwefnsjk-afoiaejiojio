//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

cell_t cells[WIDTH * HEIGHT];

void init_cells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            cells[i * HEIGHT + j].x = i;
            cells[i * HEIGHT + j].y = j;
            cells[i * HEIGHT + j].alive = rand() % 2;
        }
    }
}

void update_cells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int alive_neighbors = 0;
            if (i - 1 >= 0 && cells[i - 1 * HEIGHT + j].alive) {
                alive_neighbors++;
            }
            if (i + 1 < WIDTH && cells[i + 1 * HEIGHT + j].alive) {
                alive_neighbors++;
            }
            if (j - 1 >= 0 && cells[i * HEIGHT + j - 1].alive) {
                alive_neighbors++;
            }
            if (j + 1 < HEIGHT && cells[i * HEIGHT + j + 1].alive) {
                alive_neighbors++;
            }
            cells[i * HEIGHT + j].alive = (alive_neighbors == 2) || (alive_neighbors == 3);
        }
    }
}

void draw_cells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (cells[i * HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_cells();
    for (int i = 0; i < 100; i++) {
        update_cells();
        draw_cells();
    }
    return 0;
}