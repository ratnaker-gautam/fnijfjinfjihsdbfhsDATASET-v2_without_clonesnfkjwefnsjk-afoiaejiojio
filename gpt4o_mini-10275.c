//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // Size of the grid (N x N)
#define SITE_CLOSED 0
#define SITE_OPEN 1
#define CONNECTED 2

typedef struct {
    int grid[N][N];
    int open_sites;
} Percolation;

void initialize(Percolation *perc) {
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            perc->grid[i][j] = SITE_CLOSED;
        }
    }
    perc->open_sites = 0;
}

void open_site(Percolation *perc, int row, int col) {
    if (row < 0 || col < 0 || row >= N || col >= N) return; // Out of bounds
    if (perc->grid[row][col] == SITE_CLOSED) {
        perc->grid[row][col] = SITE_OPEN;
        perc->open_sites++;
    }
}

int is_open(Percolation *perc, int row, int col) {
    return perc->grid[row][col] == SITE_OPEN;
}

int is_full(Percolation *perc, int row, int col) {
    return perc->grid[row][col] == CONNECTED;
}

void connect_to_top(Percolation *perc, int row, int col) {
    if (row == 0 && is_open(perc, row, col)) {
        perc->grid[row][col] = CONNECTED; // Connect to top row
    }
}

// Recursive function to check connectivity
void check_connectivity(Percolation *perc, int row, int col) {
    if (row < 0 || col < 0 || row >= N || col >= N || !is_open(perc, row, col) || is_full(perc, row, col)) {
        return;
    }
    perc->grid[row][col] = CONNECTED; // Mark as connected
    
    check_connectivity(perc, row - 1, col); // Up
    check_connectivity(perc, row + 1, col); // Down
    check_connectivity(perc, row, col - 1); // Left
    check_connectivity(perc, row, col + 1); // Right
}

int percolates(Percolation *perc) {
    for (int col = 0; col < N; col++) {
        if (is_open(perc, N - 1, col) && is_full(perc, N - 1, col)) { // Check if bottom row has connection
            return 1; // Yes, it percolates
        }
    }
    return 0; // No, it does not percolate
}

void print_grid(Percolation *perc) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", perc->grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Percolation perc;
    srand(time(NULL)); // Seed for random number generator
    initialize(&perc);

    // Randomly open sites
    for (int i = 0; i < N * N; i++) {
        int row = rand() % N;
        int col = rand() % N;
        open_site(&perc, row, col);
        connect_to_top(&perc, row, col);
        check_connectivity(&perc, row, col); // Check connectivity after opening site
    }

    print_grid(&perc); // Display the grid

    if (percolates(&perc)) {
        printf("The grid percolates!\n");
    } else {
        printf("The grid does not percolate.\n");
    }

    return 0;
}