//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // Size of the grid

int grid[SIZE][SIZE]; // The grid

// Initialize the grid with random values
void init() {
    srand(time(NULL));
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Print the grid
void print() {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(grid[i][j]) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Count the number of neighbors
int count_neighbors(int x, int y) {
    int count = 0;
    for(int i = -1; i <= 1; i++) {
        for(int j = -1; j <= 1; j++) {
            if((i!= 0 || j!= 0) && grid[x + i][y + j]) {
                count++;
            }
        }
    }
    return count;
}

// Update the grid
void update() {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(i, j);
            if(neighbors == 3 || (neighbors == 2 && grid[i][j])) {
                grid[i][j] = 1;
            } else if(neighbors < 2 || neighbors > 3) {
                grid[i][j] = 0;
            }
        }
    }
}

// Main function
int main() {
    init(); // Initialize the grid
    while(1) {
        print(); // Print the grid
        update(); // Update the grid
    }
    return 0;
}