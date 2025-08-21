//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // size of the grid
#define NEIGHBOURS 8 // number of neighbouring cells

// function to print the grid
void printGrid(int grid[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// function to count the number of live neighbours
int countLiveNeighbours(int grid[SIZE][SIZE], int x, int y) {
    int count = 0;
    for(int i=-1; i<=1; i++) {
        for(int j=-1; j<=1; j++) {
            if((i+x)>=0 && (i+x)<SIZE && (j+y)>=0 && (j+y)<SIZE && grid[i+x][j+y] == 1) {
                count++;
            }
        }
    }
    return count;
}

// function to update the grid
void updateGrid(int grid[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            int liveNeighbours = countLiveNeighbours(grid, i, j);
            if(grid[i][j] == 1 && (liveNeighbours < 2 || liveNeighbours > 3)) {
                grid[i][j] = 0;
            } else if(grid[i][j] == 0 && liveNeighbours == 3) {
                grid[i][j] = 1;
            }
        }
    }
}

// function to initialize the grid randomly
void initializeGrid(int grid[SIZE][SIZE]) {
    srand(time(NULL));
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            grid[i][j] = rand() % 2; // 0 or 1
        }
    }
}

int main() {
    // initialize the grid randomly
    int grid[SIZE][SIZE];
    initializeGrid(grid);

    // print the initial grid
    printf("Initial grid:\n");
    printGrid(grid);

    // update the grid 10 times
    for(int i=0; i<10; i++) {
        updateGrid(grid);
        printf("\nGrid after %d updates:\n", i+1);
        printGrid(grid);
        fflush(stdout); // flush the output buffer
        sleep(1); // sleep for 1 second
    }

    return 0;
}