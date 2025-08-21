//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // Grid size for the percolation simulation

typedef struct {
    int grid[SIZE][SIZE];
    int full[SIZE][SIZE];
    int open_sites;
} Percolation;

void initialize(Percolation *p) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            p->grid[i][j] = 0; // Closed site
    p->open_sites = 0;

    // Initialize to closed state
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            p->full[i][j] = 0; // Non-full site
}

void open_site(Percolation *p, int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || p->grid[x][y])
        return;

    p->grid[x][y] = 1; // Open site
    p->open_sites++;

    // Check for full sites (percolation condition)
    if (x == 0) p->full[x][y] = 1; // If it's in the top row
    if (x > 0 && p->grid[x - 1][y] && p->full[x - 1][y]) p->full[x][y] = 1;
    if (x < SIZE - 1 && p->grid[x + 1][y] && p->full[x + 1][y]) p->full[x][y] = 1;
    if (y > 0 && p->grid[x][y - 1] && p->full[x][y - 1]) p->full[x][y] = 1;
    if (y < SIZE - 1 && p->grid[x][y + 1] && p->full[x][y + 1]) p->full[x][y] = 1;
}

int percolates(Percolation *p) {
    for (int j = 0; j < SIZE; j++) {
        if (p->full[SIZE - 1][j]) {
            return 1; // The system percolates
        }
    }
    return 0; // The system does not percolate 
}

void print_grid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j]) {
                printf("O "); // Open site
            } else {
                printf(". "); // Closed site
            }
        }
        printf("\n");
    }
}

void simulate(int trials) {
    for (int i = 0; i < trials; i++) {
        Percolation p;
        initialize(&p);
        int opens = 0;

        srand(time(NULL) + i); // Seed based on trial index
        while (opens < SIZE * SIZE && !percolates(&p)) {
            int x = rand() % SIZE;
            int y = rand() % SIZE;
            open_site(&p, x, y);
            opens++;
        }

        printf("Trial %d:\n", i + 1);
        print_grid(&p);
        if (percolates(&p)) {
            printf("Percolates!\n");
        } else {
            printf("Does not percolate.\n");
        }
        printf("\n");
    }
}

int main() {
    int trials = 5; // Number of trials to simulate
    simulate(trials);
    return 0;
}