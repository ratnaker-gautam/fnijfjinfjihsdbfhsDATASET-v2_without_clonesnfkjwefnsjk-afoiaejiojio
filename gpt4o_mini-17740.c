//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int visited[GRID_SIZE][GRID_SIZE];
} Percolation;

void initialize_grid(Percolation *p);
void print_grid(Percolation *p);
int percolates(Percolation *p);
void flood_fill(Percolation *p, int x, int y);
int is_valid(int x, int y);

int main() {
    srand(time(NULL));
    Percolation p;
    initialize_grid(&p);
    
    printf("Initial Grid:\n");
    print_grid(&p);

    if (percolates(&p)) {
        printf("Water percolates through the grid!\n");
    } else {
        printf("Water does NOT percolate through the grid.\n");
    }

    return 0;
}

void initialize_grid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = rand() % 2; // random 0 (blocked) or 1 (open)
            p->visited[i][j] = 0; // initialize visited array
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

int percolates(Percolation *p) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->grid[0][j] == 1 && !p->visited[0][j]) {
            flood_fill(p, 0, j);
        }
    }

    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->visited[GRID_SIZE - 1][j]) {
            return 1; // It percolates!
        }
    }
    return 0; // It does not percolate
}

void flood_fill(Percolation *p, int x, int y) {
    if (!is_valid(x, y) || p->grid[x][y] == 0 || p->visited[x][y]) {
        return; // Out of bounds or blocked or already visited
    }

    p->visited[x][y] = 1; // Mark as visited

    // Recursive calls in 4 directions
    flood_fill(p, x + 1, y); // down
    flood_fill(p, x - 1, y); // up
    flood_fill(p, x, y + 1); // right
    flood_fill(p, x, y - 1); // left
}

int is_valid(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}