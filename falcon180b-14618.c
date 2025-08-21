//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEN 100 //length of the grid
#define ROWS 20 //number of rows
#define COLS 5 //number of columns

typedef struct {
    int row;
    int col;
    int state;
} Cell;

Cell grid[LEN];
int num_cells = 0;

void init_grid() {
    for (int i = 0; i < LEN; i++) {
        grid[i].row = -1;
        grid[i].col = -1;
        grid[i].state = 0;
    }
    num_cells = 0;
}

void add_cell(int row, int col) {
    if (num_cells >= LEN) {
        printf("Error: Grid is full.\n");
        return;
    }
    grid[num_cells].row = row;
    grid[num_cells].col = col;
    grid[num_cells].state = 0;
    num_cells++;
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i * COLS + j].row!= -1 && grid[i * COLS + j].col!= -1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int top_row = -1, bottom_row = -1;
    for (int i = 0; i < num_cells; i++) {
        if (grid[i].row == 0) {
            top_row = i;
            break;
        }
    }
    for (int i = num_cells - 1; i >= 0; i--) {
        if (grid[i].row == ROWS - 1) {
            bottom_row = i;
            break;
        }
    }
    if (top_row == -1 || bottom_row == -1) {
        return;
    }
    for (int i = top_row; i <= bottom_row; i++) {
        grid[i].state = 1;
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < LEN; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        add_cell(row, col);
    }
    print_grid();
    percolate();
    print_grid();
    return 0;
}