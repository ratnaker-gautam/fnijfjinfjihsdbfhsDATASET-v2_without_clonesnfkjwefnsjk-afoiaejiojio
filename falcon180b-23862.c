//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 50
#define TIME_INTERVAL 100

void init(int grid[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid(int grid[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void update_grid(int grid[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            int count = 0;
            if(grid[i][j] == 1) {
                if(i > 0 && grid[i-1][j] == 0) {
                    grid[i][j] = 0;
                    grid[i-1][j] = 1;
                }
                else if(i < SIZE - 1 && grid[i+1][j] == 0) {
                    grid[i][j] = 0;
                    grid[i+1][j] = 1;
                }
                else if(j > 0 && grid[i][j-1] == 0) {
                    grid[i][j] = 0;
                    grid[i][j-1] = 1;
                }
                else if(j < SIZE - 1 && grid[i][j+1] == 0) {
                    grid[i][j] = 0;
                    grid[i][j+1] = 1;
                }
            }
        }
    }
}

int main() {
    int grid[SIZE][SIZE];
    init(grid);
    srand(time(NULL));
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(rand() % 2 == 0) {
                grid[i][j] = 1;
            }
        }
    }
    print_grid(grid);
    for(int i=0; i<1000; i++) {
        update_grid(grid);
        print_grid(grid);
        usleep(TIME_INTERVAL * 1000);
    }
    return 0;
}