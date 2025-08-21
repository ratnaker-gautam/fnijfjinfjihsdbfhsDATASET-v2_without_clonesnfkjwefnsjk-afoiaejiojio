//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 50
#define HEIGHT 50

typedef struct {
    int x;
    int y;
    int alive;
} Cell;

Cell cells[WIDTH * HEIGHT];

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

void draw_cells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (cells[i * HEIGHT + j].alive) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_cells() {
    int i, j, k;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            for (k = 0; k < 8; k++) {
                int neighbor_count = 0;
                int alive_neighbors = 0;
                int x = cells[i * HEIGHT + j].x + k % WIDTH;
                int y = cells[i * HEIGHT + j].y + k / WIDTH;
                if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                    if (cells[x * HEIGHT + y].alive) {
                        neighbor_count++;
                        if (cells[x * HEIGHT + y].alive == cells[i * HEIGHT + j].alive) {
                            alive_neighbors++;
                        }
                    }
                }
                cells[i * HEIGHT + j].alive = (neighbor_count >= 2 && alive_neighbors >= 2) ? 1 : 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_cells();
    draw_cells();
    for (int i = 0; i < 100; i++) {
        update_cells();
        draw_cells();
    }
    return 0;
}