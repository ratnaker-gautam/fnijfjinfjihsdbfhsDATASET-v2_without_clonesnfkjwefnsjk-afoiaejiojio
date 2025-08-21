//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Linus Torvalds
// A simple Game of Life implementation in C, inspired by Linus Torvalds

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10

// Define a 2D array to represent the grid
int grid[MAX_ROWS][MAX_COLS];

// Define a function to print the grid
void print_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j] == 0) {
                printf("- ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

// Define a function to count the neighbors of a cell
int count_neighbors(int row, int col) {
    int neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int neighbor_row = (row + i + MAX_ROWS) % MAX_ROWS;
            int neighbor_col = (col + j + MAX_COLS) % MAX_COLS;
            if (grid[neighbor_row][neighbor_col] == 1) {
                neighbors++;
            }
        }
    }
    return neighbors;
}

// Define a function to update the grid according to the rules of the Game of Life
void update_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                grid[i][j] = 0;
            } else if (grid[i][j] == 0 && neighbors == 3) {
                grid[i][j] = 1;
            }
        }
    }
}

int main() {
    // Initialize the grid randomly
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid
    print_grid();

    // Update the grid 10 times
    for (int i = 0; i < 10; i++) {
        update_grid();
        print_grid();
    }

    return 0;
}