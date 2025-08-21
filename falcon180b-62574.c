//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SIZE 10 // size of the grid
#define TRUE 1 // define true and false
#define FALSE 0

int grid[SIZE][SIZE]; // define the grid

void init() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = FALSE; // initialize the grid to false
        }
    }
}

void print() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == TRUE) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void next() {
    int count, i, j, k;
    for (i = 1; i < SIZE - 1; i++) {
        for (j = 1; j < SIZE - 1; j++) {
            count = 0; // initialize the count of live neighbors
            for (k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k == 0 && l == 0) || (k == i && l == j)) {
                        continue; // skip the current cell
                    }
                    count += grid[i + k][j + l]; // count live neighbors
                }
            }
            if (grid[i][j] == TRUE) {
                if (count < 2 || count > 3) {
                    grid[i][j] = FALSE; // cell dies due to underpopulation or overpopulation
                }
            } else {
                if (count == 3) {
                    grid[i][j] = TRUE; // cell becomes alive due to reproduction
                }
            }
        }
    }
}

int main() {
    srand(time(NULL)); // initialize random seed
    init(); // initialize the grid
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = TRUE; // randomly fill the grid with live cells
            }
        }
    }
    print(); // print the initial state of the grid
    int count = 0;
    while (count < 10) { // run the game for 10 generations
        next(); // calculate the next state of the grid
        print(); // print the next state of the grid
        count++;
    }
    return 0;
}