//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 30

int grid[ROWS][COLS];

void init() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print() {
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            if(grid[i][j] == 1) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int count = 0;
    for(int i = 0; i < ROWS; i++) {
        for(int j = 0; j < COLS; j++) {
            int liveNeighbours = 0;
            if(i > 0 && grid[i-1][j] == 1) {
                liveNeighbours++;
            }
            if(i < ROWS-1 && grid[i+1][j] == 1) {
                liveNeighbours++;
            }
            if(j > 0 && grid[i][j-1] == 1) {
                liveNeighbours++;
            }
            if(j < COLS-1 && grid[i][j+1] == 1) {
                liveNeighbours++;
            }
            if(liveNeighbours == 3) {
                grid[i][j] = 1;
            } else if(liveNeighbours == 2 && grid[i][j] == 1) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = 0;
            }
            count += grid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    print();
    for(int i = 0; i < 50; i++) {
        nextGeneration();
        print();
    }
    return 0;
}