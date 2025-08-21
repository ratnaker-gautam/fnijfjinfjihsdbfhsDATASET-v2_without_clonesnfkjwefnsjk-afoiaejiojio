//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define SIZE 512  // Dimension of the matrices

typedef struct {
    int id;           // Thread ID
    int num_threads; // Total number of threads
    int (*A)[SIZE];  // Pointer to first matrix
    int (*B)[SIZE];  // Pointer to second matrix
    int (*C)[SIZE];  // Pointer to result matrix
} ThreadData;

void* multiply(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int id = data->id;
    int num_threads = data->num_threads;
    int (*A)[SIZE] = data->A;
    int (*B)[SIZE] = data->B;
    int (*C)[SIZE] = data->C;

    for (int i = id; i < SIZE; i += num_threads) {
        for (int j = 0; j < SIZE; j++) {
            C[i][j] = 0;
            for (int k = 0; k < SIZE; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    
    return NULL;
}

void print_matrix(int (*matrix)[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void fill_matrix(int (*matrix)[SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 10;  // Fill with random values
        }
    }
}

int main() {
    srand(time(NULL));
    
    int A[SIZE][SIZE], B[SIZE][SIZE], C[SIZE][SIZE];
    
    // Fill matrices A and B with random values
    fill_matrix(A);
    fill_matrix(B);
    
    pthread_t threads[4];
    ThreadData thread_data[4];
    
    // Create and launch threads for matrix multiplication
    for (int i = 0; i < 4; i++) {
        thread_data[i].id = i;
        thread_data[i].num_threads = 4;
        thread_data[i].A = A;
        thread_data[i].B = B;
        thread_data[i].C = C;

        pthread_create(&threads[i], NULL, multiply, (void*)&thread_data[i]);
    }
    
    // Wait for all threads to finish
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the resulting matrix C (optional, can be turned off for larger sizes)
    // print_matrix(C);

    return 0;
}