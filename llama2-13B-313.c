//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define M 100
#define N 100
#define P 100

typedef struct {
    int rows;
    int cols;
    int data[M][N];
} matrix_t;

void* thread_matrix_multiply(void* arg) {
    matrix_t* A = arg;
    matrix_t* B = (matrix_t*)calloc(1, sizeof(matrix_t));
    matrix_t* C = (matrix_t*)calloc(1, sizeof(matrix_t));

    // Perform matrix multiplication
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->cols; j++) {
            for (int k = 0; k < A->cols; k++) {
                C->data[i][j] += A->data[i][k] * B->data[k][j];
            }
        }
    }

    // Print the result
    for (int i = 0; i < C->rows; i++) {
        for (int j = 0; j < C->cols; j++) {
            printf("%d ", C->data[i][j]);
        }
        printf("\n");
    }

    free(B);
    free(C);
    return NULL;
}

void* thread_element_wise_multiply(void* arg) {
    matrix_t* A = arg;
    matrix_t* B = (matrix_t*)calloc(1, sizeof(matrix_t));
    matrix_t* C = (matrix_t*)calloc(1, sizeof(matrix_t));

    // Perform element-wise multiplication
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->cols; j++) {
            C->data[i][j] = A->data[i][j] * B->data[i][j];
        }
    }

    // Print the result
    for (int i = 0; i < C->rows; i++) {
        for (int j = 0; j < C->cols; j++) {
            printf("%d ", C->data[i][j]);
        }
        printf("\n");
    }

    free(B);
    free(C);
    return NULL;
}

int main() {
    // Create matrices A and B
    matrix_t A = {M, N, (int*)calloc(M * N, sizeof(int))};
    matrix_t B = {N, P, (int*)calloc(N * P, sizeof(int))};

    // Initialize matrices with random data
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            A.data[i][j] = rand() % 10;
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < P; j++) {
            B.data[i][j] = rand() % 10;
        }
    }

    // Create threads and start them
    pthread_t threads[2];
    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[i], NULL, (void* (*)(void*))thread_matrix_multiply, &A);
    }

    pthread_create(&threads[2], NULL, (void* (*)(void*))thread_element_wise_multiply, &A);

    // Wait for the threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}