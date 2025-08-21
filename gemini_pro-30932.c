//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

// Grid dimensions
#define WIDTH 100
#define HEIGHT 100

// Number of threads
#define NUM_THREADS 4

// Cell states
#define EMPTY 0
#define FULL 1

// Thread data structure
typedef struct {
    int start_row;
    int end_row;
} thread_data;

// Grid of cells
int grid[WIDTH][HEIGHT];

// Mutex to protect the grid
pthread_mutex_t grid_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to initialize the grid
void initialize_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

// Function to open a cell
void open_cell(int x, int y) {
    // Lock the grid
    pthread_mutex_lock(&grid_mutex);

    // Check if the cell is already open
    if (grid[x][y] == EMPTY) {
        // Open the cell
        grid[x][y] = FULL;

        // Check if the cell is adjacent to any other open cells
        if (x > 0 && grid[x-1][y] == FULL) {
            // Open the cell to the left
            open_cell(x-1, y);
        }
        if (x < WIDTH-1 && grid[x+1][y] == FULL) {
            // Open the cell to the right
            open_cell(x+1, y);
        }
        if (y > 0 && grid[x][y-1] == FULL) {
            // Open the cell above
            open_cell(x, y-1);
        }
        if (y < HEIGHT-1 && grid[x][y+1] == FULL) {
            // Open the cell below
            open_cell(x, y+1);
        }
    }

    // Unlock the grid
    pthread_mutex_unlock(&grid_mutex);
}

// Function to run the simulation
void* run_simulation(void *arg) {
    // Get the thread data
    thread_data *data = (thread_data *)arg;

    // Loop through the rows assigned to this thread
    for (int i = data->start_row; i <= data->end_row; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Open the cell if it is closed
            if (grid[i][j] == EMPTY) {
                open_cell(i, j);
            }
        }
    }

    // Return NULL to indicate that the thread has finished
    return NULL;
}

// Main function
int main() {
    // Initialize the grid
    initialize_grid();

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        // Create a thread data structure
        thread_data data;
        data.start_row = i * (HEIGHT / NUM_THREADS);
        data.end_row = (i + 1) * (HEIGHT / NUM_THREADS) - 1;

        // Create the thread
        pthread_create(&threads[i], NULL, run_simulation, (void *)&data);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}