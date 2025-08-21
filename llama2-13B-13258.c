//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cell[WINDOW_WIDTH][WINDOW_HEIGHT];
} Grid;

void init_grid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            grid->cell[i][j].x = i % 2 == 0 ? 10 : 0;
            grid->cell[i][j].y = j % 2 == 0 ? 10 : 0;
        }
    }
}

void update_grid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            int alive_neighbors = count_alive_neighbors(grid, i, j);
            grid->cell[i][j].x = (grid->cell[i][j].x + alive_neighbors) % 2;
            grid->cell[i][j].y = (grid->cell[i][j].y + alive_neighbors) % 2;
        }
    }
}

int count_alive_neighbors(Grid *grid, int x, int y) {
    int alive_neighbors = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            if (grid->cell[x + i][y + j].x != 0 || grid->cell[x + i][y + j].y != 0) {
                alive_neighbors++;
            }
        }
    }
    return alive_neighbors;
}

void draw_grid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cell[i][j].x == 10) {
                printf("X ");
            } else if (grid->cell[i][j].y == 10) {
                printf("Y ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Grid grid;
    init_grid(&grid);
    update_grid(&grid);
    draw_grid(&grid);
    return 0;
}