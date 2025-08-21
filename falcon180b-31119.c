//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the grid
#define GRID_SIZE 20

// Define the initial state of the grid
int grid[GRID_SIZE][GRID_SIZE] = {
    {1, 1, 1, 1, 1},
    {1, 0, 0, 0, 1},
    {1, 1, 0, 0, 1},
    {1, 0, 1, 0, 1},
    {1, 1, 1, 1, 1}
};

// Define the next state of the grid
int next_grid[GRID_SIZE][GRID_SIZE];

// Define the number of living neighbors of a cell
int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && ny >= 0 && nx < GRID_SIZE && ny < GRID_SIZE) {
                count += grid[nx][ny];
            }
        }
    }
    return count;
}

// Define the next state of a cell
void next_cell(int x, int y) {
    int count = count_neighbors(x, y);
    if (grid[x][y] == 1) {
        if (count < 2) {
            next_grid[x][y] = 0;
        } else if (count == 2 || count == 3) {
            next_grid[x][y] = 1;
        } else {
            next_grid[x][y] = 0;
        }
    } else {
        if (count == 3) {
            next_grid[x][y] = 1;
        } else {
            next_grid[x][y] = 0;
        }
    }
}

// Define the next state of the grid
void next_generation() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            next_cell(i, j);
        }
    }
}

// Define the main game loop
void game_loop() {
    int generation = 0;
    while (1) {
        printf("Generation %d\n", generation);
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j] == 1) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        next_generation();
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                grid[i][j] = next_grid[i][j];
            }
        }
        generation++;
    }
}

// Define the main function
int main() {
    srand(time(NULL));
    game_loop();
    return 0;
}