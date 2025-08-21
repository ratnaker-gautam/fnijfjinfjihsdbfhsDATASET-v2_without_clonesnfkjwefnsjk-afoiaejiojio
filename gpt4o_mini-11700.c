//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int visited[GRID_SIZE][GRID_SIZE];
} Percolation;

void initialize_grid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = rand() % 2; // 0 for blocked, 1 for open
            p->visited[i][j] = 0; // Not visited
        }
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

int is_valid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

int dfs(Percolation *p, int x, int y) {
    if (x == GRID_SIZE - 1) return 1; // Reached the bottom
    if (!is_valid(x, y) || p->visited[x][y] || p->grid[x][y] == 0) return 0;

    p->visited[x][y] = 1;

    // Explore neighbors
    if (dfs(p, x + 1, y) || // Down
        dfs(p, x - 1, y) || // Up
        dfs(p, x, y + 1) || // Right
        dfs(p, x, y - 1)) { // Left
        return 1;
    }

    return 0;
}

int check_percolation(Percolation *p) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->grid[0][j] == 1 && !p->visited[0][j]) {
            if (dfs(p, 0, j)) {
                return 1; // Percolates
            }
        }
    }
    return 0; // Does not percolate
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Percolation p;

    initialize_grid(&p);

    printf("Generated Grid:\n");
    print_grid(&p);

    int percolates = check_percolation(&p);

    if (percolates) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}