//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define N 512 // Defining matrix size as a global constant
#define NUM_THREADS 4 // Number of threads to use

int matrixA[N][N];
int matrixB[N][N];
int matrixC[N][N];

typedef struct {
    int row_start;
    int row_end;
} ThreadData;

// Function to fill matrices with random integers
void fillMatrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 10; // Filling with numbers from 0 to 9
        }
    }
}

// Function to multiply two matrices
void *multiply(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = data->row_start; i < data->row_end; i++) {
        for (int j = 0; j < N; j++) {
            matrixC[i][j] = 0; // Initialize value for the current cell
            for (int k = 0; k < N; k++) {
                matrixC[i][j] += matrixA[i][k] * matrixB[k][j]; // Matrix multiplication
            }
        }
    }
    pthread_exit(NULL);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    fillMatrix(matrixA);
    fillMatrix(matrixB);

    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];

    // Divide workload among threads
    int rows_per_thread = N / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].row_start = i * rows_per_thread;
        threadData[i].row_end = (i + 1) * rows_per_thread;
        // Launch the thread to perform multiplication for assigned rows
        pthread_create(&threads[i], NULL, multiply, (void *)&threadData[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the result matrix (optional)
    // Uncomment the following lines to visualize output, may slow down performance
    /*
    printf("Result Matrix:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrixC[i][j]);
        }
        printf("\n");
    }
    */

    return 0;
}