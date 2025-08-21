//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_grid(int grid[8][8], int rows, int cols) {
    for(int i=0; i<rows; i++) {
        for(int j=0; j<cols; j++) {
            printf("%2d", grid[i][j]);
        }
        printf("\n");
    }
}

void reset_grid(int grid[8][8]) {
    for(int i=0; i<8; i++) {
        for(int j=0; j<8; j++) {
            grid[i][j] = 0;
        }
    }
}

void update_grid(int grid[8][8]) {
    int neighbors[8][8];
    for(int i=0; i<8; i++) {
        for(int j=0; j<8; j++) {
            neighbors[i][j] = 0;
        }
    }
    for(int i=0; i<8; i++) {
        for(int j=0; j<8; j++) {
            int count = 0;
            if(i-1 >= 0 && j-1 >= 0) {
                if(grid[i-1][j-1]) {
                    count++;
                }
            }
            if(i-1 >= 0 && j >= 0) {
                if(grid[i-1][j]) {
                    count++;
                }
            }
            if(i-1 >= 0 && j+1 < 8) {
                if(grid[i-1][j+1]) {
                    count++;
                }
            }
            if(i >= 0 && j-1 >= 0) {
                if(grid[i][j-1]) {
                    count++;
                }
            }
            if(i >= 0 && j >= 0) {
                if(grid[i][j]) {
                    count++;
                }
            }
            if(i >= 0 && j+1 < 8) {
                if(grid[i][j+1]) {
                    count++;
                }
            }
            if(i+1 < 8 && j-1 >= 0) {
                if(grid[i+1][j-1]) {
                    count++;
                }
            }
            if(i+1 < 8 && j >= 0) {
                if(grid[i+1][j]) {
                    count++;
                }
            }
            if(i+1 < 8 && j+1 < 8) {
                if(grid[i+1][j+1]) {
                    count++;
                }
            }
            if(count == 3) {
                neighbors[i][j] = 1;
            } else if(count == 2 || count == 3) {
                neighbors[i][j] = 1;
            }
        }
    }
    for(int i=0; i<8; i++) {
        for(int j=0; j<8; j++) {
            if(neighbors[i][j] == 1) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = 0;
            }
        }
    }
}

int main() {
    int grid[8][8];
    int rows = 8;
    int cols = 8;
    srand(time(NULL));
    reset_grid(grid);
    for(int i=0; i<1000; i++) {
        update_grid(grid);
        printf("Generation %d:\n", i);
        print_grid(grid, rows, cols);
        sleep(1);
    }
    return 0;
}