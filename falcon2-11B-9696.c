//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // seed the random number generator

    // define the grid dimensions
    int rows = 100;
    int cols = 100;

    // create an empty grid
    int grid[rows][cols];

    // fill the grid with walls (set all values to 0)
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            grid[i][j] = 0;
        }
    }

    // define the number of open sites to check for percolation
    int openSites = 100;

    // simulate the percolation process
    int iterations = 0;
    int percolation = 0;
    int openNeighbors = 0;
    int occupiedNeighbors = 0;
    int openSitesCounter = 0;
    int openSitesOccupied = 0;

    while (openSites > 0) {
        // randomly select an open site
        int i = rand() % rows;
        int j = rand() % cols;

        // if the selected site is open, set it to occupied and increment the counter
        if (grid[i][j] == 0) {
            grid[i][j] = 1;
            openSites--;
            openSitesCounter++;
            occupiedNeighbors++;

            // check if any of the neighboring sites are open
            if (i > 0 && j > 0 && i < rows - 1 && j < cols - 1) {
                if (grid[i - 1][j - 1] == 0 || grid[i - 1][j] == 0 || grid[i - 1][j + 1] == 0 ||
                    grid[i][j - 1] == 0 || grid[i][j + 1] == 0 || grid[i + 1][j - 1] == 0 ||
                    grid[i + 1][j] == 0 || grid[i + 1][j + 1] == 0) {
                    openNeighbors++;
                }
            }
        }

        // if the selected site is occupied, check if any of the neighboring sites are open
        else {
            if (i > 0 && j > 0 && i < rows - 1 && j < cols - 1) {
                if (grid[i - 1][j - 1] == 0 || grid[i - 1][j] == 0 || grid[i - 1][j + 1] == 0 ||
                    grid[i][j - 1] == 0 || grid[i][j + 1] == 0 || grid[i + 1][j - 1] == 0 ||
                    grid[i + 1][j] == 0 || grid[i + 1][j + 1] == 0) {
                    openNeighbors++;
                }
            }
        }

        // check if the number of open neighbors is greater than the critical value
        if (openNeighbors > openSitesOccupied) {
            openSitesOccupied = openNeighbors;
            percolation = 1;
            break;
        }

        // increment the iteration counter
        iterations++;

        // check if the maximum number of iterations has been reached
        if (iterations > openSites) {
            percolation = 0;
            break;
        }
    }

    // print the results
    printf("Open sites: %d\n", openSites);
    printf("Open sites counter: %d\n", openSitesCounter);
    printf("Occupied neighbors: %d\n", occupiedNeighbors);
    printf("Percolation: %d\n", percolation);

    return 0;
}