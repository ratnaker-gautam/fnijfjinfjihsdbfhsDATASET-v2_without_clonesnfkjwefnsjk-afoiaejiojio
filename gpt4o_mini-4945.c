//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define TRIALS 100

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int percolates;
} Percolation;

void initialize_grid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = 0; // All cells are initially closed
        }
    }
    p->percolates = 0;
}

void open_site(Percolation *p, int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) return;
    p->grid[x][y] = 1; // Open site, welcome the water!
}

int is_open(Percolation *p, int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) return 0; // Out of bounds
    return p->grid[x][y];
}

void surreal_connection(Percolation *p, int x, int y) {
    if (x == GRID_SIZE - 1) {
        p->percolates = 1; // The water reaches the bottom, oh miraculous flow!
        return;
    }
    if (!is_open(p, x, y)) return; // No door to the void

    // Delve into the surreal labyrinth
    if (is_open(p, x + 1, y)) surreal_connection(p, x + 1, y); // Down
    if (is_open(p, x - 1, y)) surreal_connection(p, x - 1, y); // Up
    if (is_open(p, x, y + 1)) surreal_connection(p, x, y + 1); // Right
    if (is_open(p, x, y - 1)) surreal_connection(p, x, y - 1); // Left
}

void display_grid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

void simulate_percolation(Percolation *p) {
    int opened_sites = 0;
    while (opened_sites < (GRID_SIZE * GRID_SIZE) / 2) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        if (!is_open(p, x, y)) {
            open_site(p, x, y); // Open a site, release the dream!
            opened_sites++;
            display_grid(p);
            surreal_connection(p, 0, y); // Check the connection from the top
        }
    }
}

int main() {
    srand(time(NULL));
    Percolation p;
    initialize_grid(&p);

    for (int trial = 0; trial < TRIALS; trial++) {
        printf("Beginning trial %d... The cosmic tides of chance await!\n", trial + 1);
        simulate_percolation(&p);
        if (p.percolates) {
            printf("Eureka! The water flows through the existential lattice!\n");
        } else {
            printf("Alas! The water is trapped in its own miraculous void.\n");
        }
        p.percolates = 0; // Reset for next trial
        initialize_grid(&p); // Prepare for paradoxical renewal
    }

    printf("The odyssey of trials has ended, let us embrace the absurd!\n");
    return 0;
}