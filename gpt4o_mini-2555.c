//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define OPEN 1
#define BLOCKED 0
#define SIZE 20  // Size of the grid

typedef struct {
    int grid[SIZE][SIZE];
    int visited[SIZE][SIZE];
} Percolation;

void initialize_grid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = (rand() % 2);  // Randomly open or blocked
            p->visited[i][j] = 0;           // Mark as unvisited
        }
    }
}

void print_grid(Percolation *p) {
    printf("Current Grid:\n");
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

void dfs(Percolation *p, int x, int y) {
    if (!is_valid(x, y) || p->visited[x][y] || p->grid[x][y] == BLOCKED) {
        return;
    }

    p->visited[x][y] = 1;  // Mark as visited

    // Explore all four directions
    dfs(p, x + 1, y);
    dfs(p, x - 1, y);
    dfs(p, x, y + 1);
    dfs(p, x, y - 1);
}

int percolates(Percolation *p) {
    for (int j = 0; j < SIZE; j++) {
        if (p->grid[0][j] == OPEN) {
            // Reset visited array for each start point on top row
            for (int i = 0; i < SIZE; i++) {
                for (int k = 0; k < SIZE; k++) {
                    p->visited[i][k] = 0;
                }
            }
            dfs(p, 0, j);
            if (p->visited[SIZE-1][j] == 1) {
                return 1;  // It percolates
            }
        }
    }
    return 0;  // It does not percolate
}

int main() {
    srand(time(0));  // Seed for random number generation
    Percolation p;

    initialize_grid(&p);
    print_grid(&p);

    if (percolates(&p)) {
        printf("The system percolates from top to bottom!\n");
    } else {
        printf("The system does NOT percolate from top to bottom.\n");
    }

    return 0;
}