//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: genius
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
    Cell cells[WINDOW_WIDTH][WINDOW_HEIGHT];
} Grid;

void init_grid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            grid->cells[i][j].x = i % 2 == 0 ? 1 : 0;
            grid->cells[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void update_grid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            int neighbors = 0;
            if (i - 1 >= 0 && grid->cells[i - 1][j].x == 1) neighbors++;
            if (i + 1 < WINDOW_WIDTH && grid->cells[i + 1][j].x == 1) neighbors++;
            if (j - 1 >= 0 && grid->cells[i][j - 1].x == 1) neighbors++;
            if (j + 1 < WINDOW_HEIGHT && grid->cells[i][j + 1].x == 1) neighbors++;

            if (neighbors == 2 || neighbors == 3) {
                grid->cells[i][j].x = 1;
            } else if (neighbors == 0) {
                grid->cells[i][j].x = 0;
            }
        }
    }
}

void draw_grid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cells[i][j].x == 1) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    init_grid(&grid);

    for (int i = 0; i < 100; i++) {
        update_grid(&grid);
        draw_grid(&grid);
    }

    return 0;
}