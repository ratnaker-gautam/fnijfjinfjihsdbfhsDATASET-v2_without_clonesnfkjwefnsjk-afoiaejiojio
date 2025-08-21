//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>

#define GRID_SIZE 100
#define NUM_THREADS 4

// The grid of cells
int grid[GRID_SIZE][GRID_SIZE];

// The number of open cells in each row
int open_cells[GRID_SIZE];

// The number of open cells in each column
int open_cols[GRID_SIZE];

// The number of open cells in each diagonal
int open_diags[2];

// The mutexes to protect the shared data structures
pthread_mutex_t grid_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t open_cells_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t open_cols_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t open_diags_mutex = PTHREAD_MUTEX_INITIALIZER;

// The thread function
void *percolate(void *args) {
    int i, j;
    int x, y;
    int count;

    // Get the thread's ID
    int tid = *(int *)args;

    // Initialize the thread's local variables
    x = tid * GRID_SIZE / NUM_THREADS;
    y = 0;
    count = 0;

    // Loop over the thread's assigned rows
    while (y < GRID_SIZE) {
        // Loop over the cells in the row
        for (i = x; i < x + GRID_SIZE / NUM_THREADS; i++) {
            // If the cell is open, increment the count
            if (grid[i][y] == 1) {
                count++;
            }
        }

        // Update the shared data structures
        pthread_mutex_lock(&open_cells_mutex);
        open_cells[y] += count;
        pthread_mutex_unlock(&open_cells_mutex);

        // Update the diagonal counts
        if (y == x) {
            pthread_mutex_lock(&open_diags_mutex);
            open_diags[0] += count;
            pthread_mutex_unlock(&open_diags_mutex);
        }
        if (y == GRID_SIZE - x - 1) {
            pthread_mutex_lock(&open_diags_mutex);
            open_diags[1] += count;
            pthread_mutex_unlock(&open_diags_mutex);
        }

        // Increment the row and column counts
        pthread_mutex_lock(&open_cols_mutex);
        for (i = x; i < x + GRID_SIZE / NUM_THREADS; i++) {
            open_cols[i] += grid[i][y];
        }
        pthread_mutex_unlock(&open_cols_mutex);

        // Increment the row
        y++;

        // Reset the count
        count = 0;
    }

    // Return the number of open cells in the thread's assigned rows
    return (void *)count;
}

int main() {
    int i, j;
    int num_open_cells;
    int num_threads;
    pthread_t threads[NUM_THREADS];
    int thread_args[NUM_THREADS];

    // Initialize the grid
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Open some cells
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
            }
        }
    }

    // Create the threads
    for (i = 0; i < NUM_THREADS; i++) {
        thread_args[i] = i;
        pthread_create(&threads[i], NULL, percolate, &thread_args[i]);
    }

    // Wait for the threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Calculate the total number of open cells
    num_open_cells = 0;
    for (i = 0; i < GRID_SIZE; i++) {
        num_open_cells += open_cells[i];
    }

    // Print the number of open cells
    printf("Number of open cells: %d\n", num_open_cells);

    // Check for percolation
    if (open_diags[0] > 0 && open_diags[1] > 0) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    return 0;
}