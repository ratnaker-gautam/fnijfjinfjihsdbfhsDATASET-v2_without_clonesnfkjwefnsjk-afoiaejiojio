//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

struct cell {
    int x;
    int y;
    int age;
    int alive;
};

void create_grid(struct cell grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j].alive = rand() % 2;
            grid[i][j].age = 0;
        }
    }
}

void print_grid(struct cell grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j].alive) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(struct cell grid[ROWS][COLS], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS].alive) {
                count++;
            }
        }
    }
    return count;
}

void next_generation(struct cell grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j].alive) {
                if (neighbors < 2 || neighbors > 3) {
                    grid[i][j].alive = 0;
                }
            } else {
                if (neighbors == 3) {
                    grid[i][j].alive = 1;
                }
            }
            grid[i][j].age++;
        }
    }
}

int main() {
    srand(time(NULL));
    struct cell grid[ROWS][COLS];
    create_grid(grid);

    while (1) {
        system("clear");
        print_grid(grid);
        next_generation(grid);
        usleep(100000);
    }

    return 0;
}