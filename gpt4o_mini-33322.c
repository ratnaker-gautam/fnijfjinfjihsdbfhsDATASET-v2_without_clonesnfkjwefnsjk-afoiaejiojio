//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define OPEN 1
#define BLOCKED 0

typedef struct {
    int** grid;
    int** openSites;
    int size;
} Percolation;

Percolation* createPercolation(int size) {
    Percolation* newPercolation = (Percolation*)malloc(sizeof(Percolation));
    newPercolation->size = size;
    
    newPercolation->grid = (int**)malloc(size * sizeof(int*));
    newPercolation->openSites = (int**)malloc(size * sizeof(int*));

    for (int i = 0; i < size; i++) {
        newPercolation->grid[i] = (int*)malloc(size * sizeof(int));
        newPercolation->openSites[i] = (int*)malloc(size * sizeof(int));
        for (int j = 0; j < size; j++) {
            newPercolation->grid[i][j] = BLOCKED;
            newPercolation->openSites[i][j] = BLOCKED;
        }
    }
    
    return newPercolation;
}

void openSite(Percolation* perc, int x, int y) {
    if (x >= 0 && x < perc->size && y >= 0 && y < perc->size) {
        perc->grid[x][y] = OPEN;
    }
}

int isOpen(Percolation* perc, int x, int y) {
    return perc->grid[x][y] == OPEN;
}

int percolates(Percolation* perc) {
    for (int j = 0; j < perc->size; j++) {
        if (isOpen(perc, 0, j) && perc->openSites[0][j] == BLOCKED) {
            dfs(perc, 0, j);
        }
    }
    
    for (int j = 0; j < perc->size; j++) {
        if (perc->openSites[perc->size - 1][j] == OPEN) {
            return 1;
        }
    }
    
    return 0;
}

void dfs(Percolation* perc, int x, int y) {
    if (x < 0 || x >= perc->size || y < 0 || y >= perc->size || !isOpen(perc, x, y) || perc->openSites[x][y] == OPEN) {
        return;
    }

    perc->openSites[x][y] = OPEN;

    // Check all four directions
    dfs(perc, x + 1, y);
    dfs(perc, x - 1, y);
    dfs(perc, x, y + 1);
    dfs(perc, x, y - 1);
}

void printGrid(Percolation* perc) {
    printf("Grid state:\n");
    for (int i = 0; i < perc->size; i++) {
        for (int j = 0; j < perc->size; j++) {
            if (perc->grid[i][j] == OPEN) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void freePercolation(Percolation* perc) {
    for (int i = 0; i < perc->size; i++) {
        free(perc->grid[i]);
        free(perc->openSites[i]);
    }
    free(perc->grid);
    free(perc->openSites);
    free(perc);
}

int main() {
    srand(time(0));
    Percolation* perc = createPercolation(SIZE);

    int numOpenSites = SIZE * SIZE / 2; // opening half of the sites
    for (int k = 0; k < numOpenSites; k++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        openSite(perc, x, y);
    }

    printGrid(perc);

    if (percolates(perc)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    freePercolation(perc);
    return 0;
}