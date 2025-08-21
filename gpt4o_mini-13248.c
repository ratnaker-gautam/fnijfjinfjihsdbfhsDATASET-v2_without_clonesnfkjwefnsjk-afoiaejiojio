//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX 1000  // Define the matrix size; we can alter this for larger matrices
#define THREADS 4 // Number of threads

int A[MAX][MAX]; // Matrix A
int B[MAX][MAX]; // Matrix B
int C[MAX][MAX]; // Resultant Matrix C

typedef struct {
    int row_start;
    int row_end;
} ThreadData;

void* multiply_matrices(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int i, j, k;

    for (i = data->row_start; i < data->row_end; ++i) {
        for (j = 0; j < MAX; ++j) {
            C[i][j] = 0; // Initialize the resulting matrix element
            for (k = 0; k < MAX; ++k) {
                C[i][j] += A[i][k] * B[k][j]; // Multiply and accumulate
            }
        }
    }
    pthread_exit(NULL);
}

void fill_matrix(int matrix[MAX][MAX], const char* name) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            matrix[i][j] = rand() % 10; // Fill with random numbers from 0 to 9
        }
    }
    printf("Matrix %s filled with random values!\n", name);
}

void print_matrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness

    fill_matrix(A, "A");
    fill_matrix(B, "B");

    pthread_t threads[THREADS];
    ThreadData thread_data[THREADS];

    // Calculate rows to process by each thread
    int rows_per_thread = MAX / THREADS;

    // Create threads to perform matrix multiplication
    for (int i = 0; i < THREADS; i++) {
        thread_data[i].row_start = i * rows_per_thread;
        if (i == THREADS - 1) {
            thread_data[i].row_end = MAX; // Last thread takes the remaining rows
        } else {
            thread_data[i].row_end = (i + 1) * rows_per_thread;
        }
        pthread_create(&threads[i], NULL, multiply_matrices, (void*)&thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Matrix multiplication completed successfully!\n");

    // Uncomment below to print matrices (may be too large if MAX is big)
    // printf("Resultant Matrix C:\n");
    // print_matrix(C);

    return 0;
}