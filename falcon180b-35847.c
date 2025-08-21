//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 100 // size of the grid
#define DROPS 500 // number of drops

int grid[SIZE][SIZE]; // the grid
int drops; // the number of drops
int top; // top of the grid

void init() {
    srand(time(NULL)); // initialize the random number generator
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0; // initialize the grid
        }
    }
    drops = DROPS; // set the number of drops
    top = 0; // initialize the top of the grid
}

void percolate() {
    int x, y;
    while (drops > 0) {
        x = rand() % SIZE; // choose a random x coordinate
        y = rand() % SIZE; // choose a random y coordinate
        if (grid[x][y] == 0) { // if the cell is empty
            grid[x][y] = 1; // mark it as wet
            drops--; // decrement the number of drops
            if (y > top) { // update the top of the grid
                top = y;
            }
        }
    }
}

void printgrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) { // if the cell is wet
                printf("*"); // print an asterisk
            } else { // otherwise
                printf(" "); // print a space
            }
        }
        printf("\n"); // move to the next line
    }
}

int main() {
    init(); // initialize the grid
    percolate(); // simulate the percolation
    printgrid(); // print the final grid
    return 0;
}