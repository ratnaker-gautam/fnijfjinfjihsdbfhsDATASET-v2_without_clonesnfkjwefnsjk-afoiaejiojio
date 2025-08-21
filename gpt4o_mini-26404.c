//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define GRID_SIZE 10
#define NUM_THREADS 5

typedef struct {
    int id;
    int grid[GRID_SIZE][GRID_SIZE]; 
} ThreadArgs;

int is_open(int grid[GRID_SIZE][GRID_SIZE], int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y] == 1;
}

void *percolate(void *args) {
    ThreadArgs *t_args = (ThreadArgs *)args;
    int id = t_args->id;
    int grid[GRID_SIZE][GRID_SIZE];
    int open_sites = 0;

    // Randomly initialize the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
            open_sites += grid[i][j]; // Counting open sites
        }
    }

    printf("Thread %d: %d open sites\n", id, open_sites);

    // Check for percolation
    for (int j = 0; j < GRID_SIZE; j++) { // Iterate over the first row
        if (grid[0][j] == 1) {
            for (int i = 0; i < GRID_SIZE; i++) {
                for (int k = 0; k < GRID_SIZE; k++) {
                    if (grid[i][k] == 1 && (i == 0 || is_open(grid, i - 1, k) || is_open(grid, i + 1, k) || is_open(grid, i, k - 1) || is_open(grid, i, k + 1))) {
                        // We've found a path from top to bottom
                        printf("Thread %d: Percolation found!\n", id);
                        pthread_exit(NULL);
                    }
                }
            }
        }
    }

    printf("Thread %d: No percolation.\n", id);
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_THREADS];
    ThreadArgs args[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].id = i;
        pthread_create(&threads[i], NULL, percolate, &args[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}