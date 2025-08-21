//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 //size of the grid
#define NUM_DROPS 100 //number of drops to simulate
#define PROBABILITY 0.5 //probability of a site being open

int grid[SIZE][SIZE]; //the grid
int num_open_sites; //number of open sites

void init_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0; //initialize all sites to be closed
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k;
    for (k = 0; k < NUM_DROPS; k++) {
        i = rand() % SIZE; //randomly choose a row
        j = rand() % SIZE; //randomly choose a column
        if (grid[i][j] == 0 && (i == 0 || grid[i-1][j] == 1)) { //if the site is closed and the site above it is open
            grid[i][j] = 1; //open the site
            num_open_sites++;
        }
    }
}

int main() {
    srand(time(NULL)); //seed the random number generator
    init_grid(); //initialize the grid
    percolate(); //simulate the percolation
    print_grid(); //print the grid
    printf("Number of open sites: %d\n", num_open_sites);
    return 0;
}