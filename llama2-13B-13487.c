//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/syscall.h>

#define GRID_SIZE 100
#define CELL_SIZE 10

typedef struct {
    int x;
    int y;
} coord_t;

typedef struct {
    coord_t position;
    int alive;
} cell_t;

#define MAP_SIZE (GRID_SIZE * GRID_SIZE)

cell_t grid[MAP_SIZE];

void init_grid() {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid[i * GRID_SIZE + j].position.x = i * CELL_SIZE;
            grid[i * GRID_SIZE + j].position.y = j * CELL_SIZE;
            grid[i * GRID_SIZE + j].alive = 1 - (i + j) % 2;
        }
    }
}

void update_grid() {
    int i, j, alive_neighbors = 0;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            int neighbor_count = 0;
            if (i - 1 >= 0 && grid[i - 1 * GRID_SIZE + j].alive) {
                neighbor_count++;
            }
            if (i + 1 < GRID_SIZE && grid[i + 1 * GRID_SIZE + j].alive) {
                neighbor_count++;
            }
            if (j - 1 >= 0 && grid[i * GRID_SIZE + j - 1].alive) {
                neighbor_count++;
            }
            if (j + 1 < GRID_SIZE && grid[i * GRID_SIZE + j + 1].alive) {
                neighbor_count++;
            }
            grid[i * GRID_SIZE + j].alive = (neighbor_count == 2 || neighbor_count == 3) && grid[i * GRID_SIZE + j].alive;
            alive_neighbors += neighbor_count;
        }
    }
}

void draw_grid() {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid[i * GRID_SIZE + j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main() {
    init_grid();
    for (int i = 0; i < 100; i++) {
        update_grid();
        draw_grid();
        usleep(100000);
    }
    return 0;
}