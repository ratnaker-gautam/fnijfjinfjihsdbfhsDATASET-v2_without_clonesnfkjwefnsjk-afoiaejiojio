//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define HEIGHT 5
#define WIDTH (SIZE - 2)
#define DROPS (HEIGHT * WIDTH)

// Define the grid
int grid[HEIGHT][WIDTH] = {0};

// Function to initialize the grid
void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

// Function to check if a site is open
int is_open(int i, int j) {
    if (i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH) {
        return 0;
    }
    return grid[i][j] == 0;
}

// Function to check if a site is full
int is_full(int i, int j) {
    if (i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH) {
        return 0;
    }
    return grid[i][j] == 1;
}

// Function to check if a site is open and below it is full
int is_open_below(int i, int j) {
    if (i < 0 || i >= HEIGHT || j < 0 || j >= WIDTH) {
        return 0;
    }
    return is_open(i, j) && is_full(i + 1, j);
}

// Function to add water to the grid
void add_water() {
    int i = rand() % HEIGHT;
    int j = rand() % WIDTH;
    while (!is_open(i, j)) {
        i = rand() % HEIGHT;
        j = rand() % WIDTH;
    }
    grid[i][j] = 1;
}

// Function to run the simulation
void percolate() {
    int count = 0;
    while (count < DROPS) {
        add_water();
        count++;
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 0) {
                printf(".");
            }
            else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    percolate();
    print_grid();
    return 0;
}