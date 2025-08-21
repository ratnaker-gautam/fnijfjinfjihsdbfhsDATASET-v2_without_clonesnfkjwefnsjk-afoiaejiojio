//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 10

// Declare a global variable for the matrix
int matrix[N][N];

// Function to initialize the matrix with random values
void init_matrix() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

// Function to print the matrix
void print_matrix() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to perform matrix multiplication
void *multiply_matrices(void *arg) {
    int start_row = *(int *) arg;
    int end_row = start_row + N / 2;

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                matrix[i][j] += matrix[i][k] * matrix[k][j];
            }
        }
    }

    pthread_exit(0);
}

// Function to perform matrix addition
void *add_matrices(void *arg) {
    int start_row = *(int *) arg;
    int end_row = start_row + N / 2;

    for (int i = start_row; i < end_row; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] += matrix[i][j] + matrix[i + N / 2][j];
        }
    }

    pthread_exit(0);
}

int main() {
    init_matrix();
    print_matrix();

    pthread_t thread_id[2];

    // Create two threads for matrix multiplication and addition
    pthread_create(&thread_id[0], NULL, multiply_matrices, (void *) 0);
    pthread_create(&thread_id[1], NULL, add_matrices, (void *) 0);

    // Join the threads
    for (int i = 0; i < 2; i++) {
        pthread_join(thread_id[i], NULL);
    }

    print_matrix();

    return 0;
}