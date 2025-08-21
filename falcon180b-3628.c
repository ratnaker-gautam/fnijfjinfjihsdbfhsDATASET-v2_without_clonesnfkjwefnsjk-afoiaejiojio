//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 //grid size
#define GENERATIONS 100 //number of generations to run

//define the grid
int grid[SIZE][SIZE];

//initialize the grid with random values
void initializeGrid() {
    srand(time(NULL));
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            grid[i][j] = rand() % 2; //randomly assign 0 or 1 to each cell
        }
    }
}

//print the grid
void printGrid() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

//count the number of live neighbors of a cell
int countLiveNeighbors(int x, int y) {
    int count = 0;
    for(int i=-1; i<=1; i++) {
        for(int j=-1; j<=1; j++) {
            if((i+x) >= 0 && (i+x) < SIZE && (j+y) >= 0 && (j+y) < SIZE) {
                count += grid[(i+x)/2][(j+y)/2]; //divide by 2 to get the center of the neighboring cell
            }
        }
    }
    count -= grid[x][y]; //exclude the current cell
    return count;
}

//update the grid for next generation
void updateGrid() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            int liveNeighbors = countLiveNeighbors(i, j);
            if(grid[i][j] == 1 && (liveNeighbors == 2 || liveNeighbors == 3)) {
                grid[i][j] = 1; //cell remains alive
            }
            else if(grid[i][j] == 0 && liveNeighbors == 3) {
                grid[i][j] = 1; //cell becomes alive
            }
            else {
                grid[i][j] = 0; //cell dies
            }
        }
    }
}

//run the game of life for a specified number of generations
int main() {
    initializeGrid();
    for(int i=0; i<GENERATIONS; i++) {
        printGrid();
        updateGrid();
    }
    return 0;
}