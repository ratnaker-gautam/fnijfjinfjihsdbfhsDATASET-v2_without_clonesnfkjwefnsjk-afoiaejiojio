//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 20
#define OPEN '.'
#define BLOCKED '#'
#define PERCOLATES '*'

typedef struct {
    char grid[SIZE][SIZE];
    bool visited[SIZE][SIZE];
} Percolation;

void initializeGrid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p->grid[i][j] = (rand() % 2) ? OPEN : BLOCKED;
            p->visited[i][j] = false;
        }
    }
}

void printGrid(Percolation *p) {
    printf("\nCurrent Grid State:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", p->grid[i][j]);
        }
        printf("\n");
    }
}

bool isInBounds(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

bool depthFirstSearch(Percolation *p, int x, int y) {
    if (x == SIZE - 1) return true; // Reached the bottom row
    if (!isInBounds(x, y) || p->visited[x][y] || p->grid[x][y] == BLOCKED) return false;

    p->visited[x][y] = true;

    // Explore neighbors: down, up, right, left
    return depthFirstSearch(p, x + 1, y) ||
           depthFirstSearch(p, x - 1, y) ||
           depthFirstSearch(p, x, y + 1) ||
           depthFirstSearch(p, x, y - 1);
}

bool checkPercolation(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        if (depthFirstSearch(p, 0, i)) {
            return true;
        }
        // Reset the visited array for the next search
        for (int a = 0; a < SIZE; a++)
            for (int b = 0; b < SIZE; b++)
                p->visited[a][b] = false;
    }
    return false; // No path was found from top to bottom
}

void markPercolation(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        if (depthFirstSearch(p, 0, i)) {
            markPath(p, 0, i);
        }
    }
}

void markPath(Percolation *p, int x, int y) {
    if (!isInBounds(x, y) || p->visited[x][y] || p->grid[x][y] == BLOCKED) 
        return;

    p->visited[x][y] = true;

    // Marking path with PERCOLATES symbol
    p->grid[x][y] = PERCOLATES;

    // Recursively mark neighbors
    markPath(p, x + 1, y);
    markPath(p, x - 1, y);
    markPath(p, x, y + 1);
    markPath(p, x, y - 1);
}

int main() {
    srand(time(NULL));
    Percolation simulation;
    initializeGrid(&simulation);
    printGrid(&simulation);

    if (checkPercolation(&simulation)) {
        printf("\nThe system percolates!\n");
        markPercolation(&simulation);
    } else {
        printf("\nThe system does not percolate.\n");
    }
    
    printGrid(&simulation);

    return 0;
}