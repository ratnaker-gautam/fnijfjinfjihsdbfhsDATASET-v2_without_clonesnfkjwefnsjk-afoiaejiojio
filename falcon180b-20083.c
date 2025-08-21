//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define NUM_CELLS (WIDTH * HEIGHT)
#define NEIGHBORS 8

typedef struct {
    int x;
    int y;
    int age;
    int alive;
} Cell;

Cell grid[NUM_CELLS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CELLS; i++) {
        grid[i].x = rand() % WIDTH;
        grid[i].y = rand() % HEIGHT;
        grid[i].age = 0;
        grid[i].alive = rand() % 2;
    }
}

void print_grid() {
    for (int i = 0; i < NUM_CELLS; i++) {
        if (grid[i].alive) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void next_generation() {
    for (int i = 0; i < NUM_CELLS; i++) {
        int alive_neighbors = 0;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                int neighbor_index = i + j * WIDTH + k * WIDTH * HEIGHT;
                if (neighbor_index >= 0 && neighbor_index < NUM_CELLS && grid[neighbor_index].alive) {
                    alive_neighbors++;
                }
            }
        }
        if (grid[i].alive) {
            if (alive_neighbors < 2) {
                grid[i].alive = 0;
            } else if (alive_neighbors > 3) {
                grid[i].alive = 0;
            }
        } else {
            if (alive_neighbors == 3) {
                grid[i].alive = 1;
            }
        }
        grid[i].age++;
    }
}

int main() {
    init();
    while (1) {
        print_grid();
        next_generation();
        usleep(100000);
    }
    return 0;
}