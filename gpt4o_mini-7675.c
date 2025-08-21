//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MATRIX_SIZE 500
#define NUM_THREADS 4

int A[MATRIX_SIZE][MATRIX_SIZE], B[MATRIX_SIZE][MATRIX_SIZE], C[MATRIX_SIZE][MATRIX_SIZE];

typedef struct {
    int row_start;
    int row_end;
} ThreadData;

void* multiply(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    for (int i = data->row_start; i < data->row_end; ++i) {
        for (int j = 0; j < MATRIX_SIZE; ++j) {
            C[i][j] = 0; // Initialize the result cell
            for (int k = 0; k < MATRIX_SIZE; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    pthread_exit(NULL);
}

void initialize_matrices() {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            A[i][j] = rand() % 10; // Fill with random values between 0-9
            B[i][j] = rand() % 10; // Fill with random values between 0-9
            C[i][j] = 0; // Initialize the result matrix
        }
    }
}

void print_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    
    initialize_matrices(); // Let's get those matrices ready for a power-packed multiplication!

    // Define the range of rows each thread will work on
    int rows_per_thread = MATRIX_SIZE / NUM_THREADS;

    for (int t = 0; t < NUM_THREADS; t++) {
        thread_data[t].row_start = t * rows_per_thread;
        thread_data[t].row_end = (t == NUM_THREADS - 1) ? MATRIX_SIZE : (t + 1) * rows_per_thread;
        printf("Thread %d will process rows %d to %d\n", t, thread_data[t].row_start, thread_data[t].row_end);

        if (pthread_create(&threads[t], NULL, multiply, (void*)&thread_data[t])) {
            fprintf(stderr, "Error creating thread %d\n", t);
            return 1; // Exit on error
        }
    }

    // Wait for all threads to finish
    for (int t = 0; t < NUM_THREADS; t++) {
        pthread_join(threads[t], NULL);
    }

    // Display the result matrix (optional)
    // Uncomment the next line to see the resulting matrix
    // print_matrix(C);

    printf("Matrix multiplication completed successfully!\n");

    return 0;
}