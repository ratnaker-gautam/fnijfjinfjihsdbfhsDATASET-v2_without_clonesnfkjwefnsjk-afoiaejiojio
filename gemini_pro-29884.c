//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 100
#define M 100

// Initialize the grid with random values
void init_grid(bool grid[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Print the grid to the console
void print_grid(bool grid[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%c", grid[i][j] ? 'O' : '.');
        }
        printf("\n");
    }
}

// Count the number of live neighbors of a cell
int count_neighbors(bool grid[N][M], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            if (x + i >= 0 && x + i < N && y + j >= 0 && y + j < M && grid[x + i][y + j]) {
                count++;
            }
        }
    }
    return count;
}

// Update the grid according to the rules of the game
void update_grid(bool grid[N][M]) {
    bool new_grid[N][M];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j]) {
                new_grid[i][j] = neighbors == 2 || neighbors == 3;
            } else {
                new_grid[i][j] = neighbors == 3;
            }
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));

    bool grid[N][M];
    init_grid(grid);

    for (int i = 0; i < 100; i++) {
        update_grid(grid);
        print_grid(grid);
        printf("\n");
    }

    return 0;
}