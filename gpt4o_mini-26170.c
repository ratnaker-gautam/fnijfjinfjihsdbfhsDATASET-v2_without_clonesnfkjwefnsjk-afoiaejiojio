//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define OPEN 1
#define BLOCKED 0

typedef struct {
    int grid[SIZE][SIZE];
    int visited[SIZE][SIZE];
} Percolation;

void initialize(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = rand() % 2; // Randomly assign OPEN (1) or BLOCKED (0)
            p->visited[i][j] = 0; // Initialize visited array
        }
    }
}

void printGrid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == OPEN) {
                printf("O "); // Open site
            } else {
                printf("X "); // Blocked site
            }
        }
        printf("\n");
    }
}

int isSafe(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

int percolates(Percolation *p, int x, int y) {
    // Check if we have reached the bottom row
    if (x == SIZE - 1) return 1;

    // Mark this site as visited
    p->visited[x][y] = 1;

    // Possible directions to visit: up, down, left, right
    int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    
    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (isSafe(newX, newY) && p->grid[newX][newY] == OPEN && !p->visited[newX][newY]) {
            if (percolates(p, newX, newY)) {
                return 1;
            }
        }
    }
    
    return 0;
}

int checkPercolation(Percolation *p) {
    for (int j = 0; j < SIZE; j++) {
        if (p->grid[0][j] == OPEN && !p->visited[0][j]) {
            if (percolates(p, 0, j)) {
                return 1; // Percolates
            }
        }
    }
    return 0; // Does not percolate
}

int main() {
    srand(time(NULL));
    Percolation p;

    initialize(&p);
    printf("Percolation Grid (O = Open, X = Blocked):\n");
    printGrid(&p);

    // Check if the system percolates
    if (checkPercolation(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}