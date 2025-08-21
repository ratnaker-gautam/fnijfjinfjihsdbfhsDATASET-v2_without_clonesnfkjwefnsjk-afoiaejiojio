//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
} coord_t;

typedef struct {
    int alive;
    coord_t position;
} cell_t;

cell_t** generate_grid(int size) {
    cell_t** grid = calloc(size, sizeof(cell_t*));
    for (int i = 0; i < size; i++) {
        grid[i] = calloc(size, sizeof(cell_t));
        for (int j = 0; j < size; j++) {
            grid[i][j].alive = (i % 2 == 0) && (j % 2 == 0);
            grid[i][j].position.x = i * CELL_SIZE;
            grid[i][j].position.y = j * CELL_SIZE;
        }
    }
    return grid;
}

void draw_grid(cell_t** grid) {
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        for (int j = 0; j < WINDOW_WIDTH; j++) {
            if (grid[i][j].alive) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void update_grid(cell_t** grid) {
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        for (int j = 0; j < WINDOW_WIDTH; j++) {
            if (grid[i][j].alive) {
                if (((i + j) % 2 == 0) && (i % 2 == 0) && (j % 2 == 0)) {
                    grid[i][j].alive = 0;
                } else if (((i + j) % 2 == 1) && (i % 2 == 0) && (j % 2 == 0)) {
                    grid[i][j].alive = 1;
                } else if (((i + j) % 2 == 0) && (i % 2 == 1) && (j % 2 == 0)) {
                    grid[i][j].alive = 1;
                } else if (((i + j) % 2 == 1) && (i % 2 == 1) && (j % 2 == 0)) {
                    grid[i][j].alive = 0;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    cell_t** grid = generate_grid(WINDOW_WIDTH * WINDOW_HEIGHT);
    draw_grid(grid);

    for (int i = 0; i < 100; i++) {
        update_grid(grid);
        draw_grid(grid);
    }

    return 0;
}