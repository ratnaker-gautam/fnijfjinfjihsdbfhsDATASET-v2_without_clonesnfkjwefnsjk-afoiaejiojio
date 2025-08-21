//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 20

void print_grid(int grid[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void generate_grid(int grid[MAX_ROWS][MAX_COLS]) {
    srand(time(0));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void count_live_neighbors(int grid[MAX_ROWS][MAX_COLS], int x, int y, int live_count) {
    int neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[x + i][y + j] == 1) {
                neighbors++;
            }
        }
    }
    live_count += neighbors;
}

void next_generation(int grid[MAX_ROWS][MAX_COLS]) {
    int new_grid[MAX_ROWS][MAX_COLS];
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int live_count = 0;
            if (grid[i][j] == 1) {
                count_live_neighbors(grid, i, j, live_count);
            }
            if (live_count == 2 || live_count == 3) {
                new_grid[i][j] = 1;
            } else {
                new_grid[i][j] = 0;
            }
        }
    }
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    int grid[MAX_ROWS][MAX_COLS];
    generate_grid(grid);
    int num_generations = 0;
    while (1) {
        printf("Generation %d:\n", num_generations);
        print_grid(grid);
        num_generations++;
        next_generation(grid);
        if (num_generations == 100) {
            break;
        }
    }
    return 0;
}