//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MATRIX_SIZE 1024
#define NUM_THREADS 8

int matrixA[MATRIX_SIZE][MATRIX_SIZE];
int matrixB[MATRIX_SIZE][MATRIX_SIZE];
int result[MATRIX_SIZE][MATRIX_SIZE];

typedef struct {
    int row_start;
    int row_end;
} ThreadData;

void *multiply_rows(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = data->row_start; i < data->row_end; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = 0; // Initialize the result position
            for (int k = 0; k < MATRIX_SIZE; k++) {
                result[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }
    pthread_exit(NULL);
}

void initialize_matrices() {
    srand(time(NULL));
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrixA[i][j] = rand() % 10;
            matrixB[i][j] = rand() % 10;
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
    int rows_per_thread = MATRIX_SIZE / NUM_THREADS;

    // Initialize the matrices
    initialize_matrices();
    
    // Start the timer
    clock_t start = clock();

    // Create threads for multi-threaded matrix multiplication
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].row_start = i * rows_per_thread;
        thread_data[i].row_end = (i + 1) * rows_per_thread;
        
        if (i == NUM_THREADS - 1) {
            thread_data[i].row_end = MATRIX_SIZE; // Last thread handles any remaining rows
        }
        
        pthread_create(&threads[i], NULL, multiply_rows, (void *)&thread_data[i]);
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Stop the timer
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Matrix multiplication completed in: %f seconds\n", time_taken);
    // Uncomment the next line to print the result matrix (may be excessively large for large matrices)
    // print_matrix(result);

    pthread_exit(NULL);
}