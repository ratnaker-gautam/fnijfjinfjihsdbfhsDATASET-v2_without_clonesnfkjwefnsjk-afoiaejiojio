//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CELL_WIDTH  10
#define CELL_HEIGHT 20
#define CELL_COLORS 8

typedef struct cell {
    int x;
    int y;
    int color;
} cell_t;

cell_t grid[CELL_WIDTH][CELL_HEIGHT];

void init_grid(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            grid[i][j].x = i * CELL_WIDTH / 10;
            grid[i][j].y = j * CELL_HEIGHT / 10;
            grid[i][j].color = (i + j) % 2 ? 1 : 0;
        }
    }
}

void draw_grid(void) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            printf("%2d ", grid[i][j].color);
        }
        printf("\n");
    }
}

void update_grid(void) {
    int i, j, next_color;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            next_color = (grid[i][j].color == 1) ? 0 : 1;
            grid[i][j].color = next_color;
            if (grid[i][j].color == 1 && grid[i][j - 1].color == 1 && grid[i][j + 1].color == 1 && grid[i][j - 1].color == grid[i][j + 1].color) {
                grid[i][j].color = 2; // alive
            }
        }
    }
}

int main(void) {
    init_grid();
    draw_grid();
    update_grid();
    draw_grid();

    return 0;
}