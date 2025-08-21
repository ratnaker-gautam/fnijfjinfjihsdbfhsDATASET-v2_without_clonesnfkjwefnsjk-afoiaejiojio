//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Percolation simulator using cellular automaton rules

#define WIDTH 50
#define HEIGHT 50

// This is the game of life sandbox
int grid[WIDTH * HEIGHT];

// Function to check if the cell is open or not
int is_open(int x, int y) {
    return grid[x * WIDTH + y] == 1;
}

// Function to set the cell to open or closed
void set_open(int x, int y, int value) {
    grid[x * WIDTH + y] = value;
}

// Function to check if the cell is on the top of the grid
int is_top(int x, int y) {
    return y == 0;
}

// Function to check if the cell is on the bottom of the grid
int is_bottom(int x, int y) {
    return y == HEIGHT - 1;
}

// Function to check if the cell is on the left of the grid
int is_left(int x, int y) {
    return x == 0;
}

// Function to check if the cell is on the right of the grid
int is_right(int x, int y) {
    return x == WIDTH - 1;
}

// Function to check if the cell has a neighbor that is open
int has_open_neighbor(int x, int y) {
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (is_open(x + i, y + j)) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to update the cell's state
void update_cell(int x, int y) {
    // If the cell is open, it stays open
    if (is_open(x, y)) {
        return;
    }
    // If the cell is closed and has an open neighbor, it opens
    if (has_open_neighbor(x, y)) {
        set_open(x, y, 1);
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", is_open(j, i));
        }
        printf("\n");
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the grid
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        grid[i] = 0;
    }

    // Open some random cells
    for (int i = 0; i < WIDTH * HEIGHT / 10; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        set_open(x, y, 1);
    }

    // Update the grid until it stabilizes
    int updated = 1;
    while (updated) {
        updated = 0;
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                update_cell(i, j);
                if (is_open(i, j) != grid[i * WIDTH + j]) {
                    updated = 1;
                }
            }
        }
    }

    // Print the final grid
    print_grid();

    return 0;
}