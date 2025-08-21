//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define OPEN 1
#define BLOCKED 0
#define WATER 2

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
} Percolation;

void initializeGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = BLOCKED;
        }
    }
}

void printGrid(Percolation *p) {
    printf("A grid of dreams:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (p->grid[i][j] == OPEN) {
                printf("🌊 ");
            } else if (p->grid[i][j] == BLOCKED) {
                printf("🌀 ");
            } else {
                printf("🌈 ");
            }
        }
        printf("\n");
    }
}

void generateRandomGrid(Percolation *p) {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = rand() % 2; // Randomly assigned OPEN or BLOCKED
        }
    }
}

int isOpen(Percolation *p, int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE) ? p->grid[x][y] == OPEN : 0;
}

void drip(Percolation *p, int x, int y) {
    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE || p->grid[x][y] == WATER) {
        return;
    }
    
    if (p->grid[x][y] == BLOCKED) {
        p->grid[x][y] = WATER;
        drip(p, x + 1, y);  // Down
        drip(p, x - 1, y);  // Up
        drip(p, x, y + 1);  // Right
        drip(p, x, y - 1);  // Left
    }
}

int percolates(Percolation *p) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->grid[0][j] == OPEN) {
            // Begin the drip from the top
            drip(p, 0, j);
        }
    }
    for (int j = 0; j < GRID_SIZE; j++) {
        // Check if the last row has Water
        if (p->grid[GRID_SIZE-1][j] == WATER) {
            return 1; // Yes, it percolates
        }
    }
    return 0; // No, it does not percolate
}

int main() {
    Percolation p;
    initializeGrid(&p);
    generateRandomGrid(&p);
    
    printf("The grid of secrets unravels...\n");
    printGrid(&p);
    
    if (percolates(&p)) {
        printf("The water whispers sweet promises, it percolates through...\n");
    } else {
        printf("Alas, the water dances in vain, no journeys through...\n");
    }
    
    printf("Behold, the enchanted grid after the rain:\n");
    printGrid(&p);
    
    return 0;
}