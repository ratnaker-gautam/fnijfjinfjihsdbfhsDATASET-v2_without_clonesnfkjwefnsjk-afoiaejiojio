//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_SIZE 100
#define NUM_NEIGHBORS 4
#define NUM_ITERATIONS 1000
#define DROP_RATE 0.5
#define INITIAL_DENSITY 0.5

int grid[MAX_SIZE][MAX_SIZE];
int num_dropped = 0;
int num_iterations = 0;

void init_grid() {
    srand(time(NULL));
    for(int i=0; i<MAX_SIZE; i++) {
        for(int j=0; j<MAX_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for(int i=0; i<MAX_SIZE; i++) {
        for(int j=0; j<MAX_SIZE; j++) {
            if(grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for(int i=-1; i<=1; i++) {
        for(int j=-1; j<=1; j++) {
            if(i == 0 && j == 0) {
                continue;
            }
            int nx = x + i;
            int ny = y + j;
            if(nx >= 0 && nx < MAX_SIZE && ny >= 0 && ny < MAX_SIZE) {
                count += grid[nx][ny];
            }
        }
    }
    return count;
}

int main() {
    init_grid();
    printf("Initial grid:\n");
    print_grid();
    for(int i=0; i<NUM_ITERATIONS; i++) {
        for(int j=0; j<MAX_SIZE; j++) {
            for(int k=0; k<MAX_SIZE; k++) {
                int count = count_neighbors(j, k);
                if(count == 0 && grid[j][k] == 0) {
                    grid[j][k] = 1;
                    num_dropped++;
                } else if(count == NUM_NEIGHBORS && grid[j][k] == 1) {
                    grid[j][k] = 0;
                    num_dropped--;
                }
            }
        }
        printf("\nIteration %d:\n", i+1);
        print_grid();
    }
    printf("\nTotal drops: %d\n", num_dropped);
    return 0;
}