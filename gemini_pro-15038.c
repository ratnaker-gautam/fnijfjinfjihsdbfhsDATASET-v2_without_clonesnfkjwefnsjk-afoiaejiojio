//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// grid size
#define WIDTH 100
#define HEIGHT 100

// number of threads
#define NUM_THREADS 4

// thread data
struct thread_data {
    int start_row;
    int end_row;
};

// the game grid
int grid[HEIGHT][WIDTH];

// the next generation grid
int next_grid[HEIGHT][WIDTH];

// mutex for grid access
pthread_mutex_t grid_mutex = PTHREAD_MUTEX_INITIALIZER;

// thread function
void *thread_func(void *arg) {
    // get thread data
    struct thread_data *data = (struct thread_data *)arg;
    
    // iterate over rows
    for (int i = data->start_row; i < data->end_row; i++) {
        // iterate over columns
        for (int j = 0; j < WIDTH; j++) {
            // get neighbors count
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) continue;
                    if (i + k < 0 || i + k >= HEIGHT) continue;
                    if (j + l < 0 || j + l >= WIDTH) continue;
                    neighbors += grid[i + k][j + l];
                }
            }
            
            // apply game of life rules
            if (grid[i][j] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    next_grid[i][j] = 0;
                } else {
                    next_grid[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    next_grid[i][j] = 1;
                } else {
                    next_grid[i][j] = 0;
                }
            }
        }
    }
    
    return NULL;
}

int main() {
    // initialize random number generator
    srand(time(NULL));
    
    // initialize grid with random values
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    
    // create threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        struct thread_data data;
        data.start_row = i * HEIGHT / NUM_THREADS;
        data.end_row = (i + 1) * HEIGHT / NUM_THREADS;
        pthread_create(&threads[i], NULL, thread_func, &data);
    }
    
    // join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // copy next generation grid to current grid
    pthread_mutex_lock(&grid_mutex);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = next_grid[i][j];
        }
    }
    pthread_mutex_unlock(&grid_mutex);
    
    // print grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}