//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void init_grid(char grid[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2 == 0? 1 : 0;
        }
    }
}

void print_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }
}

void next_generation(char grid[ROWS][COLS]) {
    char new_grid[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = 0;
            if (i > 0 && grid[i - 1][j]) {
                alive_neighbors++;
            }
            if (i < ROWS - 1 && grid[i + 1][j]) {
                alive_neighbors++;
            }
            if (j > 0 && grid[i][j - 1]) {
                alive_neighbors++;
            }
            if (j < COLS - 1 && grid[i][j + 1]) {
                alive_neighbors++;
            }
            if (alive_neighbors == 3 || alive_neighbors == 2 && grid[i][j]) {
                new_grid[i][j] = 1;
            } else {
                new_grid[i][j] = 0;
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    char grid[ROWS][COLS];
    init_grid(grid);
    while (1) {
        print_grid(grid);
        next_generation(grid);
        printf("Press enter to continue...\n");
        getchar();
    }
    return 0;
}