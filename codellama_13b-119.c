//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    Coord coords;
    int state;
} Cell;

void print_grid(Cell grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j].state == 0) {
                printf("  ");
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

void update_grid(Cell grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k < 2; k++) {
                for (int l = -1; l < 2; l++) {
                    if (i + k >= 0 && i + k < ROWS && j + l >= 0 && j + l < COLS) {
                        alive_neighbors += grid[i + k][j + l].state;
                    }
                }
            }
            if (grid[i][j].state == 1 && (alive_neighbors < 2 || alive_neighbors > 3)) {
                grid[i][j].state = 0;
            } else if (grid[i][j].state == 0 && alive_neighbors == 3) {
                grid[i][j].state = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Cell grid[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j].coords.x = i;
            grid[i][j].coords.y = j;
            grid[i][j].state = rand() % 2;
        }
    }
    print_grid(grid);
    for (int i = 0; i < 100; i++) {
        update_grid(grid);
        print_grid(grid);
        sleep(1);
    }
    return 0;
}