//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 100
#define ALIVE 1
#define DEAD 0

// Function to initialize the grid with random cells
void init_grid(int grid[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2; // Randomly set cell to alive or dead
        }
    }
}

// Function to print the current state of the grid
void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of alive neighbors around a cell
int count_neighbors(int grid[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int row = (y + i + ROWS) % ROWS; // Wrap around edges of grid
            int col = (x + j + COLS) % COLS;
            if ((i!= 0 || j!= 0) && grid[row][col] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the grid based on the rules of the game
void update_grid(int grid[ROWS][COLS]) {
    int new_grid[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == ALIVE && (alive_neighbors < 2 || alive_neighbors > 3)) {
                new_grid[i][j] = DEAD;
            } else if (grid[i][j] == DEAD && alive_neighbors == 3) {
                new_grid[i][j] = ALIVE;
            } else {
                new_grid[i][j] = grid[i][j];
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Main function to run the game
int main() {
    int grid[ROWS][COLS];
    init_grid(grid);
    int generation = 0;

    while (1) {
        print_grid(grid);
        printf("Generation %d\n", generation);
        update_grid(grid);
        generation++;
        usleep(100000); // Pause for 100ms between generations
    }

    return 0;
}