//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define NUM_CARS 50

// Function prototypes
void init_grid(int grid[NUM_ROWS][NUM_COLS]);
void print_grid(int grid[NUM_ROWS][NUM_COLS]);
void add_car(int grid[NUM_ROWS][NUM_COLS], int row, int col);
void move_cars(int grid[NUM_ROWS][NUM_COLS]);
void simulate_traffic(int grid[NUM_ROWS][NUM_COLS], int num_iterations);

int main() {
    int grid[NUM_ROWS][NUM_COLS];
    init_grid(grid);

    // Add cars to the grid
    for (int i = 0; i < NUM_CARS; i++) {
        int row = rand() % NUM_ROWS;
        int col = rand() % NUM_COLS;
        add_car(grid, row, col);
    }

    int num_iterations = 100;
    simulate_traffic(grid, num_iterations);

    return 0;
}

void init_grid(int grid[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid(int grid[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void add_car(int grid[NUM_ROWS][NUM_COLS], int row, int col) {
    grid[row][col] = 1;
}

void move_cars(int grid[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (grid[i][j] == 1) {
                // Move the car forward
                if (j < NUM_COLS - 1 && grid[i][j + 1] == 0) {
                    grid[i][j] = 0;
                    grid[i][j + 1] = 1;
                } else if (i < NUM_ROWS - 1 && grid[i + 1][j] == 0) {
                    grid[i][j] = 0;
                    grid[i + 1][j] = 1;
                }
            }
        }
    }
}

void simulate_traffic(int grid[NUM_ROWS][NUM_COLS], int num_iterations) {
    srand(time(NULL));

    for (int i = 0; i < num_iterations; i++) {
        move_cars(grid);
        printf("Iteration %d:\n", i + 1);
        print_grid(grid);
        printf("\n");
    }
}