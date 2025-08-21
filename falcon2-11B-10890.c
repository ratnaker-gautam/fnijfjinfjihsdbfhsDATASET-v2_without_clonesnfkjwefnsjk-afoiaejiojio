//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20
#define TOTAL_SITES 400
#define PERCENTAGE_OCCUPIED 0.50
#define PROBABILITY_OF_CONNECTION 0.01

int main(int argc, char *argv[]) {
    // Initialize the grid of occupied and unoccupied sites
    int grid[ROWS][COLS] = {0};
    int occupied_sites = 0;
    
    // Randomly set a percentage of sites to be occupied
    srand(time(NULL));
    for (int i = 0; i < TOTAL_SITES; i++) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        grid[r][c] = 1;
        if (rand() % 100 < PERCENTAGE_OCCUPIED) {
            occupied_sites++;
        }
    }
    
    // Simulate the percolation process by connecting adjacent occupied sites with a probability of connection
    for (int i = 0; i < TOTAL_SITES; i++) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (grid[r][c] && (rand() % 100 < PROBABILITY_OF_CONNECTION)) {
            grid[r][c] = 1;
            grid[r - 1][c] = 1;
            grid[r + 1][c] = 1;
            grid[r][c - 1] = 1;
            grid[r][c + 1] = 1;
        }
    }
    
    // Count the number of occupied sites in the final grid
    int occupied_sites_final = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j]) {
                occupied_sites_final++;
            }
        }
    }
    
    // Print the results
    printf("Initial number of occupied sites: %d\n", occupied_sites);
    printf("Final number of occupied sites: %d\n", occupied_sites_final);
    printf("Percentage of occupied sites in the final grid: %f%%\n", ((double) occupied_sites_final / TOTAL_SITES) * 100);
    
    return 0;
}