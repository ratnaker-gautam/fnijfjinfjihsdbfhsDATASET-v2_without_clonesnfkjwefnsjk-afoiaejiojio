//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define OPEN 1
#define CLOSED 0

typedef struct {
    int grid[SIZE][SIZE];
    int percolates;
} Percolation;

void initialize_grid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = CLOSED; // Initially, all sites are closed
        }
    }
    p->percolates = 0;
}

void print_grid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

void open_site(Percolation *p, int x, int y) {
    if (is_valid(x, y) && p->grid[x][y] == CLOSED) {
        p->grid[x][y] = OPEN;
    }
}

void check_percolation(Percolation *p) {
    for (int j = 0; j < SIZE; j++) {
        if (p->grid[0][j] == OPEN) {
            if (explore(p, 0, j)) {
                p->percolates = 1;
                return;
            }
        }
    }
}

int explore(Percolation *p, int x, int y) {
    if (x == SIZE - 1) return 1; // Reached the bottom row
    if (!is_valid(x, y) || p->grid[x][y] == CLOSED) return 0;

    p->grid[x][y] = CLOSED; // Marks the cell as visited

    // Explore neighbors (down, up, right, left)
    if (explore(p, x + 1, y) || explore(p, x - 1, y) || 
        explore(p, x, y + 1) || explore(p, x, y - 1)) {
        return 1;
    }
    return 0;
}

void random_open_sites(Percolation *p, float probability) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((float)rand() / RAND_MAX < probability) {
                open_site(p, i, j);
            }
        }
    }
}

int main() {
    Percolation p;
    initialize_grid(&p);

    float threshold = 0.5; // 50% chance to open a site
    random_open_sites(&p, threshold);

    printf("Initial Percolation Grid:\n");
    print_grid(&p);

    check_percolation(&p);

    if (p.percolates) {
        printf("\nThe system percolates!\n");
    } else {
        printf("\nThe system does NOT percolate.\n");
    }

    return 0;
}