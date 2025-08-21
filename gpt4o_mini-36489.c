//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define THRESHOLD 0.5

typedef enum { BLOCKED, OPEN } Cell;

typedef struct {
    Cell grid[SIZE][SIZE];
} Percolation;

void initialize(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = (rand() / (double)RAND_MAX < THRESHOLD) ? OPEN : BLOCKED;
        }
    }
}

void print_grid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char symbol = (p->grid[i][j] == OPEN) ? '.' : '#';
            printf("%c ", symbol);
        }
        printf("\n");
    }
    printf("\n");
}

int is_open(Percolation *p, int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE && p->grid[x][y] == OPEN);
}

int percolates(Percolation *p) {
    for (int j = 0; j < SIZE; j++) {
        if (is_open(p, 0, j)) {
            if (tumble_through(p, 0, j)) {
                return 1;
            }
        }
    }
    return 0;
}

int tumble_through(Percolation *p, int x, int y) {
    if (x == SIZE - 1) {
        return 1; // Reached the bottom
    }
    if (!is_open(p, x, y)) {
        return 0; // Blocked
    }
    p->grid[x][y] = BLOCKED; // Mark as visited

    int directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    for (int d = 0; d < 4; d++) {
        int new_x = x + directions[d][0];
        int new_y = y + directions[d][1];
        if (tumble_through(p, new_x, new_y)) {
            return 1;
        }
    }
    return 0; // No exit found
}

void surrealize(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j] == OPEN && (i % 2 == 0 || j % 2 == 0)) {
                p->grid[i][j] = BLOCKED; // Close some openings for a surreal effect
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Percolation p;
    initialize(&p);
    printf("Initial Configuration:\n");
    print_grid(&p);
    
    surrealize(&p);
    printf("Surreal Configuration:\n");
    print_grid(&p);
    
    if (percolates(&p)) {
        printf("The liquid flows through the surreal landscape!\n");
    } else {
        printf("The liquid is trapped in a dream!\n");
    }
    
    return 0;
}