//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MATRIX_SIZE 4  // Define matrix size

int matrixA[MATRIX_SIZE][MATRIX_SIZE];
int matrixB[MATRIX_SIZE][MATRIX_SIZE];
int resultMatrix[MATRIX_SIZE][MATRIX_SIZE];

typedef struct {
    int row;
} ThreadData;

void* multiplyRow(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int row = data->row;
    
    for (int j = 0; j < MATRIX_SIZE; j++) {
        resultMatrix[row][j] = 0; // Initialize the result cell
        for (int k = 0; k < MATRIX_SIZE; k++) {
            resultMatrix[row][j] += matrixA[row][k] * matrixB[k][j];
        }
    }

    pthread_exit(NULL);
}

void printMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    pthread_t threads[MATRIX_SIZE];
    ThreadData threadData[MATRIX_SIZE];

    // Initialize matrices with random values
    printf("Matrix A:\n");
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrixA[i][j] = rand() % 10; // Values between 0 and 9
            printf("%d ", matrixA[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix B:\n");
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrixB[i][j] = rand() % 10; // Values between 0 and 9
            printf("%d ", matrixB[i][j]);
        }
        printf("\n");
    }

    // Create threads for each row of the resulting matrix
    for (int i = 0; i < MATRIX_SIZE; i++) {
        threadData[i].row = i;
        if (pthread_create(&threads[i], NULL, multiplyRow, (void*)&threadData[i])) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < MATRIX_SIZE; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the resulting matrix
    printf("\nResulting Matrix (A * B):\n");
    printMatrix(resultMatrix);

    pthread_exit(NULL); // End main thread
    return 0;
}