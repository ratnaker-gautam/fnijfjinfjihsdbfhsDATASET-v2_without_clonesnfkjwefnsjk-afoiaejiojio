//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20     // Size of the grid
#define OPEN 1           // Open site
#define BLOCKED 0        // Blocked site

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int percolates;
} Percolation;

void initialize_grid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = BLOCKED; // All sites start as blocked
        }
    }
    p->percolates = 0;
}

void open_site(Percolation *p, int i, int j) {
    if (i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE) {
        p->grid[i][j] = OPEN; // Open the site
    }
}

void print_grid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

int is_connected(int grid[GRID_SIZE][GRID_SIZE], int x1, int y1, int x2, int y2) {
    if (x1 < 0 || x1 >= GRID_SIZE || y1 < 0 || y1 >= GRID_SIZE ||
        x2 < 0 || x2 >= GRID_SIZE || y2 < 0 || y2 >= GRID_SIZE) {
        return 0;
    }
    return grid[x1][y1] == OPEN && grid[x2][y2] == OPEN;
}

void check_percolation(Percolation *p) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (is_connected(p->grid, 0, j, GRID_SIZE - 1, j)) {
            p->percolates = 1; // Mark as percolating
            return;
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Percolation p;
    initialize_grid(&p);
    
    // Randomly open sites in the grid
    for (int attempts = 0; attempts < 50; attempts++) {
        int random_i = rand() % GRID_SIZE;
        int random_j = rand() % GRID_SIZE;
        open_site(&p, random_i, random_j);
    }

    printf("Percolation Grid:\n");
    print_grid(&p);

    check_percolation(&p);
    if (p.percolates) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    // Optional: Users can open more sites
    int user_i, user_j;
    while (1) {
        printf("Enter a site to open (row and column) or -1 to exit: ");
        scanf("%d %d", &user_i, &user_j);
        if (user_i == -1 || user_j == -1) {
            break;
        }
        open_site(&p, user_i, user_j);
        check_percolation(&p);
        print_grid(&p);
        if (p.percolates) {
            printf("The system percolates!\n");
            break;
        } else {
            printf("The system does not percolate.\n");
        }
    }

    return 0;
}