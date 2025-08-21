//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 30 // Change the size of the grid to increase or decrease the complexity of the simulation

int grid[SIZE][SIZE]; // The grid where the percolation will take place
int num_sites = 0; // The number of sites in the grid
int num_open_sites = 0; // The number of open sites in the grid
int num_connected_sites = 0; // The number of connected sites in the grid
int threshold = 0; // The threshold for percolation

void init_grid() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            grid[i][j] = 0; // 0 represents a closed site, while 1 represents an open site
        }
    }
}

void add_site() {
    int i, j;
    do {
        i = rand() % SIZE;
        j = rand() % SIZE;
    } while(grid[i][j] == 1);

    grid[i][j] = 1;
    num_sites++;

    if(num_sites > 0 && num_open_sites == 0) {
        threshold = SIZE * SIZE / 2; // Set the threshold for percolation
    }
}

void percolate() {
    int i, j, k, l;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(grid[i][j] == 1) {
                num_open_sites++;

                if(i > 0 && grid[i-1][j] == 1) {
                    grid[i][j] = 1;
                    grid[i-1][j] = 1;
                    num_connected_sites++;
                }

                if(i < SIZE-1 && grid[i+1][j] == 1) {
                    grid[i][j] = 1;
                    grid[i+1][j] = 1;
                    num_connected_sites++;
                }

                if(j > 0 && grid[i][j-1] == 1) {
                    grid[i][j] = 1;
                    grid[i][j-1] = 1;
                    num_connected_sites++;
                }

                if(j < SIZE-1 && grid[i][j+1] == 1) {
                    grid[i][j] = 1;
                    grid[i][j+1] = 1;
                    num_connected_sites++;
                }
            }
        }
    }
}

void print_grid() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init_grid();
    int i;
    for(i = 0; i < SIZE * SIZE / 4; i++) {
        add_site();
    }

    percolate();

    printf("Threshold: %d\n", threshold);
    printf("Number of sites: %d\n", num_sites);
    printf("Number of open sites: %d\n", num_open_sites);
    printf("Number of connected sites: %d\n", num_connected_sites);

    print_grid();

    return 0;
}