//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10
#define GENERATIONS 100
#define NUM_THREADS 4

int grid[HEIGHT][WIDTH];
int newGrid[HEIGHT][WIDTH];

void initializeGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j] ? 'O' : '.');
        }
        printf("\n");
    }
    usleep(200000); // Sleep to create a delay for better visualization
}

void *updateCells(void *arg) {
    int thread_part = *((int *)arg);
    int start_row = (HEIGHT / NUM_THREADS) * thread_part;
    int end_row = (HEIGHT / NUM_THREADS) * (thread_part + 1);

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int alive_neighbors = 0;
            for (int x = -1; x <= 1; x++) {
                for (int y = -1; y <= 1; y++) {
                    if (x == 0 && y == 0) continue; // Skip the cell itself
                    int ni = (i + x + HEIGHT) % HEIGHT; // Wrap around
                    int nj = (j + y + WIDTH) % WIDTH;   // Wrap around
                    alive_neighbors += grid[ni][nj];
                }
            }
            
            // Apply rules of Conway's Game of Life
            if (grid[i][j] == 1 && (alive_neighbors < 2 || alive_neighbors > 3)) {
                newGrid[i][j] = 0; // Cell dies
            } else if (grid[i][j] == 0 && alive_neighbors == 3) {
                newGrid[i][j] = 1; // Cell becomes alive
            } else {
                newGrid[i][j] = grid[i][j]; // Cell remains unchanged
            }
        }
    }

    return NULL;
}

void updateGrid() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    for (int gen = 0; gen < GENERATIONS; gen++) {
        for (int i = 0; i < NUM_THREADS; i++) {
            thread_ids[i] = i;
            pthread_create(&threads[i], NULL, updateCells, &thread_ids[i]);
        }

        for (int i = 0; i < NUM_THREADS; i++) {
            pthread_join(threads[i], NULL);
        }

        memcpy(grid, newGrid, sizeof(grid));
        printGrid();
    }
}

int main() {
    srand(time(NULL));
    initializeGrid();
    updateGrid();

    return 0;
}