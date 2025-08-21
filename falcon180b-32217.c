//Falcon-180B DATASET v1.0 Category: Data mining ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 10
#define NUM_ROWS 1000
#define NUM_COLS 1000
#define MAX_VALUE 1000

// Global matrix to be filled with random numbers
int matrix[NUM_ROWS][NUM_COLS];

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to fill matrix with random numbers
void *fill_matrix(void *arg) {
    int row = *(int *) arg;
    int col;

    for (col = 0; col < NUM_COLS; col++) {
        pthread_mutex_lock(&mutex);
        matrix[row][col] = rand() % MAX_VALUE;
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

// Function to print matrix
void print_matrix() {
    int row, col;

    for (row = 0; row < NUM_ROWS; row++) {
        for (col = 0; col < NUM_COLS; col++) {
            printf("%d ", matrix[row][col]);
        }
        printf("\n");
    }
}

int main() {
    int i, j;
    pthread_t threads[NUM_THREADS];
    int rows_per_thread = NUM_ROWS / NUM_THREADS;

    // Initialize random seed
    srand(time(NULL));

    // Fill matrix with random numbers
    for (i = 0; i < NUM_THREADS; i++) {
        for (j = i * rows_per_thread; j < (i + 1) * rows_per_thread && j < NUM_ROWS; j++) {
            pthread_create(&threads[i], NULL, fill_matrix, &j);
        }
    }

    // Join threads
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print matrix
    print_matrix();

    return 0;
}