//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 512  // Define the size of the matrices
#define NUM_THREADS 4 // Number of threads to create

typedef struct {
    int (*a)[SIZE];
    int (*b)[SIZE];
    int (*result)[SIZE];
    int row_start;
    int row_end;
} matrix_args;

void* multiply_matrices(void* args) {
    matrix_args* matrices = (matrix_args*)args;
    for (int i = matrices->row_start; i < matrices->row_end; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrices->result[i][j] = 0;  // Initialize the resultant matrix entry
            for (int k = 0; k < SIZE; k++) {
                matrices->result[i][j] += matrices->a[i][k] * matrices->b[k][j];
            }
        }
    }
    return NULL;
}

void initialize_matrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 10; // Random values between 0 and 9
        }
    }
}

void print_matrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness

    int a[SIZE][SIZE], b[SIZE][SIZE], result[SIZE][SIZE];
    initialize_matrix(a);
    initialize_matrix(b);
    
    // Benchmark start time
    clock_t start = clock();
    
    // Create pthreads and structure data
    pthread_t threads[NUM_THREADS];
    matrix_args args[NUM_THREADS];
    
    int rows_per_thread = SIZE / NUM_THREADS;
    
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].a = a;
        args[i].b = b;
        args[i].result = result;
        args[i].row_start = i * rows_per_thread;
        args[i].row_end = (i == NUM_THREADS - 1) ? SIZE : (i + 1) * rows_per_thread;

        pthread_create(&threads[i], NULL, multiply_matrices, (void*)&args[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Benchmark end time
    clock_t end = clock();
    
    // Print result matrix (comment these two lines to avoid too much output)
    // printf("Resultant Matrix:\n");
    // print_matrix(result);

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Matrix multiplication completed in %f seconds.\n", time_spent);
    
    return 0;
}