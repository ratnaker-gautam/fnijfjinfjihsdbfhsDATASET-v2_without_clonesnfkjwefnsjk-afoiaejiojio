//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>

#define SIZE 20
#define THREAD_COUNT 10

int grid[SIZE][SIZE];
pthread_mutex_t mutex;

void *percolate(void *arg) {
    int id = *(int *)arg;
    srand(time(NULL) + id); // Seed random number generator for each thread

    for (int i = 0; i < 10; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;

        pthread_mutex_lock(&mutex);
        if (grid[x][y] == 0) { // Check if site is closed
            grid[x][y] = 1; // Open site
            printf("Thread %d opened site (%d, %d)\n", id, x, y);
        }
        pthread_mutex_unlock(&mutex);

        usleep(100000); // Sleep for 100 milliseconds
    }

    return NULL;
}

void displayGrid() {
    printf("\nGrid State:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j] ? 'o' : '.');
        }
        printf("\n");
    }
}

int main() {
    // Initialize grid and mutex
    pthread_t threads[THREAD_COUNT];
    int thread_ids[THREAD_COUNT];
    pthread_mutex_init(&mutex, NULL);

    // Initialize grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0; // 0 means closed site
        }
    }

    // Create threads
    for (int i = 0; i < THREAD_COUNT; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, percolate, (void *)&thread_ids[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display final grid state
    displayGrid();

    // Clean up
    pthread_mutex_destroy(&mutex);
    return 0;
}