//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int percolation(int gridSize) {
    int grid[gridSize][gridSize];
    srand(time(NULL));
    
    int numVisits = 0;
    int numPercolated = 0;
    while (numVisits < gridSize * gridSize) {
        int r = rand() % 100;
        if (r < 10) {
            int i = rand() % gridSize;
            int j = rand() % gridSize;
            if (grid[i][j] == 0) {
                grid[i][j] = 1;
                numPercolated++;
                int k = i;
                while (k < gridSize && k >= 0) {
                    if (k == i || k == j) {
                        k++;
                        continue;
                    }
                    if (grid[k][j] == 0) {
                        grid[k][j] = 1;
                        numPercolated++;
                        k++;
                    }
                }
                k = j;
                while (k < gridSize && k >= 0) {
                    if (k == i || k == j) {
                        k++;
                        continue;
                    }
                    if (grid[i][k] == 0) {
                        grid[i][k] = 1;
                        numPercolated++;
                        k++;
                    }
                }
            }
        }
        numVisits++;
    }
    
    printf("Percolation completed!\n");
    printf("Total cells visited: %d\n", numVisits);
    printf("Total cells percolated: %d\n", numPercolated);
    
    return numPercolated;
}

int main() {
    int gridSize = 10;
    int numPercolated = percolation(gridSize);
    printf("Number of percolated cells: %d\n", numPercolated);
    return 0;
}