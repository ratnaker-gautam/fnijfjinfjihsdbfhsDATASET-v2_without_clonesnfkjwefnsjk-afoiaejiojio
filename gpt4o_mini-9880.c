//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int grid[SIZE][SIZE];
    bool visited[SIZE][SIZE];
} Percolation;

void initializePercolation(Percolation* p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = 0; // Closed site
            p->visited[i][j] = false; // Not visited
        }
    }
}

void openSite(Percolation* p, int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
        p->grid[x][y] = 1; // Open site
    }
}

bool isInBounds(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void dfs(Percolation* p, int x, int y) {
    if (!isInBounds(x, y) || p->grid[x][y] == 0 || p->visited[x][y]) return;

    p->visited[x][y] = true;

    dfs(p, x - 1, y); // Up
    dfs(p, x + 1, y); // Down
    dfs(p, x, y - 1); // Left
    dfs(p, x, y + 1); // Right
}

bool percolates(Percolation* p) {
    for (int j = 0; j < SIZE; j++) {
        if (p->grid[0][j] == 1 && !p->visited[0][j]) {
            dfs(p, 0, j);
        }
    }

    for (int j = 0; j < SIZE; j++) {
        if (p->visited[SIZE - 1][j]) {
            return true;
        }
    }
    return false;
}

void printGrid(Percolation* p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(p->grid[i][j] == 1 ? "O " : "X ");
        }
        printf("\n");
    }
}

void fillRandomSites(Percolation* p, int openCount) {
    srand(time(NULL));
    for (int i = 0; i < openCount; ) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (p->grid[x][y] == 0) {
            openSite(p, x, y);
            i++;
        }
    }
}

int main() {
    Percolation percolation;
    initializePercolation(&percolation);
    
    int openSites = SIZE * SIZE / 2; // Open half of the sites
    fillRandomSites(&percolation, openSites);

    printf("Grid representation (O = open, X = blocked): \n");
    printGrid(&percolation);
    
    if (percolates(&percolation)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
  
    return 0;
}