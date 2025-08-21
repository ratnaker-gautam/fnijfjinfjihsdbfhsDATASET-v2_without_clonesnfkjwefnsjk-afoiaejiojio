//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define GRID_SIZE 20
#define NUM_THREADS 4

int grid[GRID_SIZE][GRID_SIZE];
int newgrid[GRID_SIZE][GRID_SIZE];

void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    printf("\033[H\033[J"); // Clear the terminal
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j] ? 'O' : '.');
        }
        printf("\n");
    }
    fflush(stdout);
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int ni = (x + i + GRID_SIZE) % GRID_SIZE;
            int nj = (y + j + GRID_SIZE) % GRID_SIZE;
            count += grid[ni][nj];
        }
    }
    return count;
}

void* update_grid_section(void* arg) {
    int thread_id = *(int*)arg;
    int rows_per_thread = GRID_SIZE / NUM_THREADS;
    int start_row = thread_id * rows_per_thread;
    int end_row = (thread_id + 1) * rows_per_thread;

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                newgrid[i][j] = 0; // Cell dies
            } else if (grid[i][j] == 0 && neighbors == 3) {
                newgrid[i][j] = 1; // Cell becomes alive
            } else {
                newgrid[i][j] = grid[i][j]; // Lives on or stays dead
            }
        }
    }
    return NULL;
}

void update_grid() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, update_grid_section, &thread_ids[i]);
    }
    
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Copy new grid to original grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = newgrid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();

    while (1) {
        print_grid();
        update_grid();
        usleep(200000); // Sleep for 200ms
    }
    
    return 0;
}