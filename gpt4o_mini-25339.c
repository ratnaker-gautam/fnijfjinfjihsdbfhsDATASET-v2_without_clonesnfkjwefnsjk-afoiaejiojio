//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 4 // Size of the matrices (NxN)
#define THREAD_COUNT 2 // Number of threads

int A[N][N], B[N][N], C[N][N];

// Structure to hold parameters for each thread
typedef struct {
    int row_start;
    int row_end;
} thread_data_t;

// Function to perform matrix multiplication
void* matrix_multiply(void* arg) {
    thread_data_t* data = (thread_data_t*)arg;
    int i, j, k;

    for (i = data->row_start; i < data->row_end; ++i) {
        for (j = 0; j < N; ++j) {
            C[i][j] = 0; // Initialize C[i][j]
            for (k = 0; k < N; ++k) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return NULL;
}

// Function to populate matrices A and B with random values
void initialize_matrices() {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            A[i][j] = rand() % 10; // Random value between 0 and 9
            B[i][j] = rand() % 10; // Random value between 0 and 9
            C[i][j] = 0; // Initialize C to zero
        }
    }
}

// Function to print matrix
void print_matrix(int matrix[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    pthread_t threads[THREAD_COUNT];
    thread_data_t thread_data[THREAD_COUNT];

    // Initialize matrices
    initialize_matrices();

    // Print input matrices
    printf("Matrix A:\n");
    print_matrix(A);
    printf("Matrix B:\n");
    print_matrix(B);

    // Create threads for matrix multiplication
    int rows_per_thread = N / THREAD_COUNT;
    for (int i = 0; i < THREAD_COUNT; ++i) {
        thread_data[i].row_start = i * rows_per_thread;
        thread_data[i].row_end = (i == THREAD_COUNT - 1) ? N : (i + 1) * rows_per_thread; // Last thread takes the remaining rows
        pthread_create(&threads[i], NULL, matrix_multiply, (void*)&thread_data[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREAD_COUNT; ++i) {
        pthread_join(threads[i], NULL);
    }

    // Print the resulting matrix
    printf("Resulting Matrix C:\n");
    print_matrix(C);

    return 0;
}