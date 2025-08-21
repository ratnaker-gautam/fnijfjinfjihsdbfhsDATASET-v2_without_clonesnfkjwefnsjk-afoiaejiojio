//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 20
#define NUM_COLS 30
#define NUM_DROPS 1000
#define DROP_PROB 0.5

// Define the grid structure
typedef struct {
    int row;
    int col;
    int is_open;
} Cell;

// Initialize the grid with closed cells
void init_grid(Cell grid[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            grid[i][j].row = i;
            grid[i][j].col = j;
            grid[i][j].is_open = 0;
        }
    }
}

// Check if a cell is open
int is_open(Cell grid[NUM_ROWS][NUM_COLS], int row, int col) {
    if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS) {
        return grid[row][col].is_open;
    }
    return 0;
}

// Open a cell
void open_cell(Cell grid[NUM_ROWS][NUM_COLS], int row, int col) {
    if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS) {
        grid[row][col].is_open = 1;
    }
}

// Check if a cell is on the border
int is_border(Cell grid[NUM_ROWS][NUM_COLS], int row, int col) {
    if (row == 0 || row == NUM_ROWS - 1 || col == 0 || col == NUM_COLS - 1) {
        return 1;
    }
    return 0;
}

// Check if a cell is open and has an open neighbor
int has_open_neighbor(Cell grid[NUM_ROWS][NUM_COLS], int row, int col) {
    if (is_open(grid, row, col)) {
        if (is_open(grid, row - 1, col) || is_open(grid, row + 1, col) || is_open(grid, row, col - 1) || is_open(grid, row, col + 1)) {
            return 1;
        }
    }
    return 0;
}

// Percolate the grid
void percolate(Cell grid[NUM_ROWS][NUM_COLS], int num_drops) {
    for (int i = 0; i < num_drops; i++) {
        int row = rand() % NUM_ROWS;
        int col = rand() % NUM_COLS;
        if (is_open(grid, row, col)) {
            if (has_open_neighbor(grid, row, col)) {
                open_cell(grid, row, col);
            }
        }
    }
}

// Print the grid
void print_grid(Cell grid[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (grid[i][j].is_open) {
                printf("*");
            } else {
                printf("-");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Cell grid[NUM_ROWS][NUM_COLS];
    init_grid(grid);
    percolate(grid, NUM_DROPS);
    print_grid(grid);
    return 0;
}