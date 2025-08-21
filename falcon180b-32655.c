//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 40
#define N_DROPS 100

// Function to initialize the grid with obstacles
void initialize_grid(char grid[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Function to check if a cell is open
int is_open(int row, int col, char grid[MAX_ROWS][MAX_COLS]) {
    if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS) {
        if (grid[row][col] == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check the neighbors of a cell
int check_neighbors(int row, int col, char grid[MAX_ROWS][MAX_COLS]) {
    int count = 0;
    if (is_open(row - 1, col, grid)) {
        count++;
    }
    if (is_open(row + 1, col, grid)) {
        count++;
    }
    if (is_open(row, col - 1, grid)) {
        count++;
    }
    if (is_open(row, col + 1, grid)) {
        count++;
    }
    return count;
}

// Function to simulate the percolation process
void simulate_percolation(char grid[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < N_DROPS; i++) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        if (is_open(row, col, grid)) {
            grid[row][col] = 1;
        }
    }

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            int count = check_neighbors(i, j, grid);
            if (grid[i][j] == 0 && count == 3) {
                grid[i][j] = 1;
            }
        }
    }
}

// Function to print the grid
void print_grid(char grid[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (grid[i][j] == 0) {
                printf("-");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char grid[MAX_ROWS][MAX_COLS];
    initialize_grid(grid);
    simulate_percolation(grid);
    print_grid(grid);
    return 0;
}