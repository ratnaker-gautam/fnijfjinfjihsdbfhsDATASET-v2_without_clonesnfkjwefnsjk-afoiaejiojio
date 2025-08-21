//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_SIZE 20

typedef struct {
    int row;
    int col;
} Cell;

void init(Cell *grid, int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            grid[i * size + j].row = -1;
            grid[i * size + j].col = -1;
        }
    }
}

void add_water(Cell *grid, int size, int row, int col) {
    if (row >= 0 && row < size && col >= 0 && col < size) {
        grid[row * size + col].row = row;
        grid[row * size + col].col = col;
    }
}

void print_grid(Cell *grid, int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (grid[i * size + j].row >= 0) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate(Cell *grid, int size) {
    int i, j, count = 0;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (grid[i * size + j].row >= 0) {
                count++;
            }
        }
    }
    if (count == size * size) {
        printf("The water has percolated!\n");
    }
}

int main() {
    srand(time(NULL));
    Cell grid[MAX_SIZE * MAX_SIZE];
    init(grid, MAX_SIZE);
    int size = rand() % MAX_SIZE + 2;
    int water_count = 0;
    while (water_count < size * size) {
        int row = rand() % size;
        int col = rand() % size;
        if (grid[row * size + col].row == -1) {
            add_water(grid, size, row, col);
            water_count++;
        }
    }
    print_grid(grid, size);
    percolate(grid, size);
    return 0;
}