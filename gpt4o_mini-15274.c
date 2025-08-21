//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 1000  // Size of the matrices
#define NUM_THREADS 4  // Number of threads to use

// Global matrices
int A[SIZE][SIZE], B[SIZE][SIZE], C[SIZE][SIZE];

// Structure for passing arguments to each thread
typedef struct {
    int thread_id;
    int num_threads;
} ThreadData;

void* multiply(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int thread_id = data->thread_id;
    int num_threads = data->num_threads;

    for (int i = thread_id; i < SIZE; i += num_threads) {
        for (int j = 0; j < SIZE; j++) {
            C[i][j] = 0;  // Initialize the result matrix
            for (int k = 0; k < SIZE; k++) {
                C[i][j] += A[i][k] * B[k][j];  // Perform multiplication
            }
        }
    }
    return NULL;
}

void initialize_matrices() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            A[i][j] = rand() % 10;  // Random values for matrix A
            B[i][j] = rand() % 10;  // Random values for matrix B
            C[i][j] = 0;  // Initialize matrix C
        }
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    srand(time(NULL));  // Seed random number generator

    // Initialize matrices A and B
    initialize_matrices();

    // Create threads for matrix multiplication
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].num_threads = NUM_THREADS;
        pthread_create(&threads[i], NULL, multiply, (void*)&thread_data[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Optionally print the resulting matrix (comment out for performance)
    /*
    printf("Result matrix C:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }
    */

    return 0;
}