//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: modular
// game_of_life.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROW 20
#define COL 20
#define STATUS_ALIVE 1
#define STATUS_DEAD 0

typedef struct {
    int status;
    int row;
    int col;
} Cell;

void init_grid(Cell grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].status = STATUS_DEAD;
            grid[i][j].row = i;
            grid[i][j].col = j;
        }
    }
}

void display_grid(Cell grid[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (grid[i][j].status == STATUS_ALIVE) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void update_grid(Cell grid[ROW][COL]) {
    Cell new_grid[ROW][COL];
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k < 2; k++) {
                for (int l = -1; l < 2; l++) {
                    if (i + k >= 0 && i + k < ROW && j + l >= 0 && j + l < COL) {
                        if (grid[i + k][j + l].status == STATUS_ALIVE) {
                            alive_neighbors++;
                        }
                    }
                }
            }
            if (grid[i][j].status == STATUS_ALIVE) {
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    new_grid[i][j].status = STATUS_DEAD;
                } else {
                    new_grid[i][j].status = STATUS_ALIVE;
                }
            } else {
                if (alive_neighbors == 3) {
                    new_grid[i][j].status = STATUS_ALIVE;
                } else {
                    new_grid[i][j].status = STATUS_DEAD;
                }
            }
        }
    }
    memcpy(grid, new_grid, sizeof(Cell) * ROW * COL);
}

int main() {
    srand(time(NULL));

    Cell grid[ROW][COL];
    init_grid(grid);

    for (int i = 0; i < 100; i++) {
        display_grid(grid);
        update_grid(grid);
        printf("\n");
    }

    return 0;
}