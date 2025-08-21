//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define OPEN 1
#define BLOCKED 0

typedef struct {
    int **grid;
    int size;
} Percolation;

Percolation* create_percolation(int size) {
    Percolation *p = (Percolation *)malloc(sizeof(Percolation));
    p->size = size;

    p->grid = (int **)malloc(size * sizeof(int *));
    for (int i = 0; i < size; ++i) {
        p->grid[i] = (int *)malloc(size * sizeof(int));
        for (int j = 0; j < size; ++j) {
            p->grid[i][j] = BLOCKED; // Initialize all sites to blocked
        }
    }
    return p;
}

void free_percolation(Percolation *p) {
    for (int i = 0; i < p->size; ++i) {
        free(p->grid[i]);
    }
    free(p->grid);
    free(p);
}

void open_site(Percolation *p, int row, int col) {
    if (row >= 0 && row < p->size && col >= 0 && col < p->size) {
        p->grid[row][col] = OPEN;
    }
}

int is_open(Percolation *p, int row, int col) {
    return (row >= 0 && row < p->size && col >= 0 && col < p->size && p->grid[row][col] == OPEN);
}

int dfs(Percolation *p, int row, int col, int visited[][p->size]) {
    if (row == p->size - 1) return 1; // Reached the bottom

    visited[row][col] = 1; // Mark this cell as visited

    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}}; // Right, Down, Left, Up

    for (int i = 0; i < 4; ++i) {
        int newRow = row + directions[i][0];
        int newCol = col + directions[i][1];
        if (is_open(p, newRow, newCol) && !visited[newRow][newCol]) {
            if (dfs(p, newRow, newCol, visited)) {
                return 1;
            }
        }
    }
    return 0;
}

int percolates(Percolation *p) {
    int visited[p->size][p->size]; // Visited array for DFS initialization
    for (int i = 0; i < p->size; ++i) {
        for (int j = 0; j < p->size; ++j) {
            visited[i][j] = 0; // Initialize visited array
        }
    }

    for (int col = 0; col < p->size; ++col) {
        if (is_open(p, 0, col) && !visited[0][col]) {
            if (dfs(p, 0, col, visited)) {
                return 1; // Found a path from top to bottom
            }
        }
    }
    return 0; // No path found
}

void generate_random_percolation(Percolation *p, double probability) {
    srand(time(NULL));
    for (int i = 0; i < p->size; ++i) {
        for (int j = 0; j < p->size; ++j) {
            if ((double)rand() / RAND_MAX < probability) {
                open_site(p, i, j);
            }
        }
    }
}

void print_grid(Percolation *p) {
    for (int i = 0; i < p->size; ++i) {
        for (int j = 0; j < p->size; ++j) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int size;
    double probability;

    printf("Enter grid size (N x N): ");
    scanf("%d", &size);
    printf("Enter probability of opening a site (0-1): ");
    scanf("%lf", &probability);

    Percolation *percolation = create_percolation(size);
    generate_random_percolation(percolation, probability);
    print_grid(percolation);

    if (percolates(percolation)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    free_percolation(percolation);
    return 0;
}