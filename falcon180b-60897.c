//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

// Function prototypes
void create_grid(char grid[ROWS][COLS]);
void print_grid(const char grid[ROWS][COLS]);
int check_neighbors(int row, int col, char grid[ROWS][COLS]);
void Percolation(int row, int col, char grid[ROWS][COLS]);

int main() {
    srand(time(NULL));
    char grid[ROWS][COLS] = {0};
    create_grid(grid);
    Percolation(0, 0, grid);
    print_grid(grid);
    return 0;
}

// Function to create an empty grid
void create_grid(char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = '.';
        }
    }
}

// Function to print the grid
void print_grid(const char grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is open and has no neighbors
int check_neighbors(int row, int col, char grid[ROWS][COLS]) {
    int count = 0;
    if (row > 0 && grid[row - 1][col] == '.') {
        count++;
    }
    if (col > 0 && grid[row][col - 1] == '.') {
        count++;
    }
    if (row < ROWS - 1 && grid[row + 1][col] == '.') {
        count++;
    }
    if (col < COLS - 1 && grid[row][col + 1] == '.') {
        count++;
    }
    return count;
}

// Function to simulate percolation
void Percolation(int row, int col, char grid[ROWS][COLS]) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    if (grid[row][col]!= '.') {
        return;
    }
    int neighbors = check_neighbors(row, col, grid);
    if (neighbors == 0) {
        grid[row][col] = '*';
    } else if (neighbors == 1) {
        grid[row][col] = '.';
    } else {
        grid[row][col] = '*';
    }
}