//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 40
#define COLS 80

typedef struct cell_t {
    int x;
    int y;
    int age;
    int live_neighbors;
} Cell;

Cell grid[ROWS][COLS];
int num_cells = 0;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].age = 0;
            grid[i][j].live_neighbors = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (grid[i][j].live_neighbors > 0) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(Cell cell) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) {
                continue;
            }
            int x = cell.x + i;
            int y = cell.y + j;
            if (x >= 0 && x < ROWS && y >= 0 && y < COLS) {
                count += grid[x][y].live_neighbors;
            }
        }
    }
    return count;
}

void update_grid() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            grid[i][j].live_neighbors = count_neighbors(grid[i][j]);
            if (grid[i][j].live_neighbors == 2 || grid[i][j].live_neighbors == 3) {
                grid[i][j].age = 0;
            } else if (grid[i][j].live_neighbors > 3) {
                grid[i][j].age = 1;
            } else {
                grid[i][j].age = 2;
            }
        }
    }
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (grid[i][j].age == 0) {
                grid[i][j].live_neighbors = count_neighbors(grid[i][j]);
                if (grid[i][j].live_neighbors == 3) {
                    grid[i][j].age = 1;
                }
            } else if (grid[i][j].age == 1) {
                grid[i][j].age = 2;
            }
        }
    }
}

int main() {
    init_grid();
    int num_iterations = 0;
    while (num_iterations < 100) {
        print_grid();
        update_grid();
        ++num_iterations;
        usleep(100000);
    }
    return 0;
}