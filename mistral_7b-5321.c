//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <time.h>

#define N 10 // Grid size
#define G 100 // Number of grains to pour

bool grid[N][N]; // 2D array to represent the grid
int open_sites; // Number of open sites

// Function to print the grid
void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a site is open
bool is_open(int i, int j) {
    return i >= 0 && i < N && j >= 0 && j < N && grid[i][j] == 0;
}

// Function to pour grains at a random site
void pour_grain() {
    int i, j;
    do {
        i = rand() % N;
        j = rand() % N;
    } while (grid[i][j] != 0);

    grid[i][j] = 1;
    open_sites++;
}

// Function to simulate percolation
void simulate() {
    open_sites = 0;

    // Initialize the grid with all sites closed
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // Pour grains
    for (int g = 0; g < G; g++) {
        pour_grain();

        // Check if the grain has caused percolation
        bool percolated = false;
        for (int i = 0; i < N; i++) {
            if (i == 0) {
                for (int j = 0; j < N; j++) {
                    if (is_open(i, j)) {
                        grid[i][j] = 1;
                        percolated = true;
                        break;
                    }
                }

                if (percolated) {
                    break;
                }
            }
        }

        if (percolated) {
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Initial Grid:\n");
    simulate();
    print_grid();

    return 0;
}