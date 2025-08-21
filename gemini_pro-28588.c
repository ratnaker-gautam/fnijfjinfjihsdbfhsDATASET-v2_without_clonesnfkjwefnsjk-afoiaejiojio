//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Grid size

// Grid of sites
int grid[N][N];

// Function to open a site
void open_site(int i, int j) {
    grid[i][j] = 1;
}

// Function to check if a site is open
int is_open(int i, int j) {
    return grid[i][j] == 1;
}

// Function to check if a site is connected to the top
int is_connected_to_top(int i, int j) {
    if (i == 0) {
        return 1;
    } else {
        return is_open(i - 1, j);
    }
}

// Function to check if a site is connected to the bottom
int is_connected_to_bottom(int i, int j) {
    if (i == N - 1) {
        return 1;
    } else {
        return is_open(i + 1, j);
    }
}

// Function to check if a site is connected to the left
int is_connected_to_left(int i, int j) {
    if (j == 0) {
        return 1;
    } else {
        return is_open(i, j - 1);
    }
}

// Function to check if a site is connected to the right
int is_connected_to_right(int i, int j) {
    if (j == N - 1) {
        return 1;
    } else {
        return is_open(i, j + 1);
    }
}

// Function to check if a site is connected to any other site
int is_connected(int i, int j) {
    return is_connected_to_top(i, j) || is_connected_to_bottom(i, j) || is_connected_to_left(i, j) || is_connected_to_right(i, j);
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // Open some sites
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (rand() % 100 < 50) {
                open_site(i, j);
            }
        }
    }

    // Print the grid
    print_grid();

    // Check if the system percolates
    int percolates = 0;
    for (int i = 0; i < N; i++) {
        if (is_connected_to_top(i, 0)) {
            percolates = 1;
            break;
        }
    }

    // Print the result
    if (percolates) {
        printf("The system percolates.\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}