//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30

// Function to create the grid
void create_grid(char grid[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = '.';
        }
    }
}

// Function to print the grid
void print_grid(char grid[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is open
int is_open(char grid[HEIGHT][WIDTH], int x, int y) {
    if (grid[y][x] == '.') {
        return 1;
    }
    return 0;
}

// Function to check if a cell is full
int is_full(char grid[HEIGHT][WIDTH], int x, int y) {
    if (grid[y][x] == '#') {
        return 1;
    }
    return 0;
}

// Function to check if a cell is on the border
int is_border(int x, int y) {
    if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
        return 1;
    }
    return 0;
}

// Function to check if a cell is open and on the border
int is_open_border(char grid[HEIGHT][WIDTH], int x, int y) {
    if (is_open(grid, x, y) && is_border(x, y)) {
        return 1;
    }
    return 0;
}

// Function to simulate the percolation process
void percolate(char grid[HEIGHT][WIDTH]) {
    int i, j, count = 0;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (is_open_border(grid, j, i)) {
                if (rand() % 2 == 0) {
                    grid[i][j] = '#';
                    count++;
                }
            }
        }
    }
    printf("Percolation completed with %d cells filled.\n", count);
}

int main() {
    char grid[HEIGHT][WIDTH];
    create_grid(grid);
    print_grid(grid);
    percolate(grid);
    return 0;
}