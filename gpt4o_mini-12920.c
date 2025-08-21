//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 10
#define NUM_THREADS 4

typedef struct {
    int grid[SIZE][SIZE];
    pthread_mutex_t mutex;
} PercolationSystem;

void initializeGrid(PercolationSystem *system) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            system->grid[i][j] = 0; // All sites are initially blocked
}

void printGrid(PercolationSystem *system) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            printf(system->grid[i][j] ? "1 " : "0 ");
        printf("\n");
    }
    printf("\n");
}

int isValid(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

void *openSite(void *arg) {
    PercolationSystem *system = (PercolationSystem *)arg;
    int x = rand() % SIZE;
    int y = rand() % SIZE;

    pthread_mutex_lock(&system->mutex);
    if (system->grid[x][y] == 0) {
        system->grid[x][y] = 1; // Open the site
        printf("Thread %ld opened site (%d, %d)\n", pthread_self(), x, y);
    }
    pthread_mutex_unlock(&system->mutex);
    return NULL;
}

int checkPercolation(PercolationSystem *system) {
    // A simplified version: checking if the first column can connect to the last column
    for (int i = 0; i < SIZE; i++) {
        if (system->grid[i][0] == 1) {
            for (int j = 0; j < SIZE; j++) {
                if (system->grid[i][j] == 1 && system->grid[i][SIZE - 1] == 1)
                    return 1; // Percolation occurs
            }
        }
    }
    return 0; // No percolation
}

int main() {
    srand(time(NULL));
    PercolationSystem system;
    pthread_t threads[NUM_THREADS];

    pthread_mutex_init(&system.mutex, NULL);
    initializeGrid(&system);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, openSite, (void *)&system);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Final grid state:\n");
    printGrid(&system);

    if (checkPercolation(&system)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }
    
    pthread_mutex_destroy(&system.mutex);
    return 0;
}