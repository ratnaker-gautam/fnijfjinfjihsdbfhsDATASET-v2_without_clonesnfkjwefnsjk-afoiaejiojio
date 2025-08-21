//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 50
#define HEIGHT 20
#define THREADS 4

int grid[HEIGHT][WIDTH];
int newGrid[HEIGHT][WIDTH];
pthread_mutex_t mutex;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2; // Randomly assign cells
        }
    }
}

int count_neighbors(int y, int x) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int ni = (y + i + HEIGHT) % HEIGHT;
            int nj = (x + j + WIDTH) % WIDTH;
            count += grid[ni][nj];
        }
    }
    return count;
}

void* update_grid(void* arg) {
    int thread_id = *(int*)arg;
    int rows_per_thread = HEIGHT / THREADS;
    int start_row = thread_id * rows_per_thread;
    int end_row = (thread_id == THREADS - 1) ? HEIGHT : start_row + rows_per_thread;

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == 1) {
                newGrid[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                newGrid[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy newGrid to grid with mutex lock to prevent data races
    pthread_mutex_lock(&mutex);
    for (int i = start_row; i < end_row; i++) {
        memcpy(&grid[i], &newGrid[i], WIDTH * sizeof(int));
    }
    pthread_mutex_unlock(&mutex);
    
    return NULL;
}

void print_grid() {
    printf("\033[H\033[J"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(grid[i][j] == 1 ? "█" : " ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    pthread_t threads[THREADS];
    int thread_ids[THREADS];
    pthread_mutex_init(&mutex, NULL);

    initialize_grid();

    while (1) {
        print_grid();
        // Create threads to update the grid
        for (int i = 0; i < THREADS; i++) {
            thread_ids[i] = i;
            pthread_create(&threads[i], NULL, update_grid, &thread_ids[i]);
        }
        // Wait for all threads to finish
        for (int i = 0; i < THREADS; i++) {
            pthread_join(threads[i], NULL);
        }
        usleep(100000); // Sleep for 100 milliseconds for visualization
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}