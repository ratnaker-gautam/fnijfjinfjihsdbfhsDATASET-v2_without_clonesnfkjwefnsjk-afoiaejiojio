//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10

typedef struct {
    bool grid[SIZE][SIZE];
    bool visited[SIZE][SIZE];
} Percolation;

void initialize_percolation(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = rand() % 2; // Randomly assign open (1) or blocked (0)
            p->visited[i][j] = false; // Initially, all cells are unvisited
        }
    }
}

void print_grid(Percolation *p) {
    printf("The grid of love:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (p->grid[i][j]) {
                printf("♥ "); // Open site
            } else {
                printf("☼ "); // Blocked site
            }
        }
        printf("\n");
    }
}

bool is_valid(int x, int y) {
    return (x >= 0 && x < SIZE && y >= 0 && y < SIZE);
}

bool can_percolate(Percolation *p, int x, int y) {
    if (!is_valid(x, y) || p->visited[x][y] || !p->grid[x][y]) {
        return false;
    }

    // Mark this cell as visited
    p->visited[x][y] = true;

    // If we reached the last row, love has percolated
    if (x == SIZE - 1) {
        return true;
    }


    // Recursion to check all four directions (up, down, left, right)
    return can_percolate(p, x + 1, y) || can_percolate(p, x - 1, y) ||
           can_percolate(p, x, y + 1) || can_percolate(p, x, y - 1);
}

bool check_percolation(Percolation *p) {
    for (int j = 0; j < SIZE; j++) {
        if (can_percolate(p, 0, j)) {
            return true; // Love can flow from top to bottom
        }
    }
    return false; // Love cannot flow through the grid
}

void romantic_percolation_simulator() {
    srand(time(NULL)); // Seed for randomness
    Percolation p;
    initialize_percolation(&p);
    print_grid(&p);
    if (check_percolation(&p)) {
        printf("The love flows, uniting our hearts!\n");
    } else {
        printf("Alas, the love remains blocked, yearning to connect...\n");
    }
}

int main() {
    printf("Welcome to the Romantic Percolation Simulator!\n");
    romantic_percolation_simulator();
    return 0;
}