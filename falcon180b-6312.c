//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 100
#define GRID_SIZE (ROWS * COLS)

typedef struct {
    int x;
    int y;
} Point;

typedef enum {
    DEAD = 0,
    ALIVE = 1
} Cell;

Cell grid[GRID_SIZE];

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i] = DEAD;
    }
}

void set_cell(int x, int y, Cell state) {
    if (x >= 0 && x < ROWS && y >= 0 && y < COLS) {
        grid[y * ROWS + x] = state;
    }
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i] == ALIVE) {
            printf("*");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(y + i) * ROWS + (x + j)]) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    Cell new_grid[GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        new_grid[i] = DEAD;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i] == ALIVE) {
            int neighbors = count_neighbors(i / COLS, i % COLS);
            if (neighbors == 2 || neighbors == 3) {
                set_cell(i / COLS, i % COLS, ALIVE);
            } else if (neighbors > 3) {
                set_cell(i / COLS, i % COLS, DEAD);
            }
        } else {
            int neighbors = count_neighbors(i / COLS, i % COLS);
            if (neighbors == 3) {
                set_cell(i / COLS, i % COLS, ALIVE);
            }
        }
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i] = new_grid[i];
    }
}

int main() {
    init_grid();

    int x, y;
    printf("Enter coordinates: ");
    scanf("%d %d", &x, &y);

    set_cell(x, y, ALIVE);

    while (1) {
        print_grid();
        next_generation();
        usleep(100000);
    }

    return 0;
}