//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

//Defining the size of the grid
#define SIZE 20

//Defining the initial number of obstacles
#define INIT_OBSTACLES 20

//Defining the number of obstacles to add in each iteration
#define OBSTACLES_TO_ADD 3

//Defining the number of iterations
#define NUM_ITERATIONS 10

//Defining the maximum number of drops per iteration
#define MAX_DROPS 100

int main() {
    int grid[SIZE][SIZE];
    int num_obstacles = INIT_OBSTACLES;
    int drops = 0;
    int i, j;
    srand(time(NULL));

    //Initialize the grid with obstacles
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    //Add additional obstacles in each iteration
    for(i=0; i<NUM_ITERATIONS; i++) {
        for(j=0; j<SIZE; j++) {
            if(grid[i][j] == 0) {
                grid[i][j] = 1;
                num_obstacles++;
            }
        }
    }

    //Run the percolation simulation
    for(i=0; i<NUM_ITERATIONS; i++) {
        drops = 0;
        while(drops < MAX_DROPS) {
            int x = rand() % SIZE;
            int y = rand() % SIZE;
            if(grid[x][y] == 0) {
                grid[x][y] = 1;
                drops++;
            }
        }
        printf("Iteration %d: %d drops\n", i+1, drops);
    }

    return 0;
}