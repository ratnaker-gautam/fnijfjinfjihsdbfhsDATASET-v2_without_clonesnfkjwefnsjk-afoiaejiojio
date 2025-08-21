//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define GRID_SIZE 20
#define OPEN 1
#define BLOCKED 0
#define TOP 0
#define BOTTOM (GRID_SIZE - 1)

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    bool visited[GRID_SIZE][GRID_SIZE];
} Percolation;

void initialize(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->grid[i][j] = (rand() % 100 < 60) ? OPEN : BLOCKED; // 60% chance of being open
            p->visited[i][j] = false;
        }
    }
}

void printGrid(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (p->grid[i][j] == OPEN) {
                printf(". ");
            } else {
                printf("# ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool inBounds(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

void dfs(Percolation *p, int x, int y) {
    if (!inBounds(x, y) || p->visited[x][y] || p->grid[x][y] == BLOCKED) {
        return;
    }
    p->visited[x][y] = true;

    // Explore neighbors
    dfs(p, x + 1, y); // down
    dfs(p, x - 1, y); // up
    dfs(p, x, y + 1); // right
    dfs(p, x, y - 1); // left
}

bool percolates(Percolation *p) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->grid[TOP][j] == OPEN && !p->visited[TOP][j]) {
            dfs(p, TOP, j);
        }
    }
    for (int j = 0; j < GRID_SIZE; j++) {
        if (p->visited[BOTTOM][j]) {
            return true;
        }
    }
    return false;
}

void freeVisited(Percolation *p) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            p->visited[i][j] = false;
        }
    }
}

int main() {
    srand(time(0));
    Percolation p;

    initialize(&p);
    printGrid(&p);
    
    if (percolates(&p)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    freeVisited(&p);
    return 0;
}