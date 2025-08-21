//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 4 // Size of the matrices

// Struct to hold arguments for threading
typedef struct {
    int (*a)[MAX]; // Pointer to first matrix
    int (*b)[MAX]; // Pointer to second matrix
    int (*result)[MAX]; // Pointer to result matrix
    int row; // Row index for the result
} ThreadData;

// Function to multiply a row of the first matrix with the second matrix
void *multiply(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int j = 0; j < MAX; j++) {
        data->result[data->row][j] = 0; // Initialize result cell
        for (int k = 0; k < MAX; k++) {
            data->result[data->row][j] += data->a[data->row][k] * data->b[k][j];
        }
    }
    pthread_exit(NULL);
}

// Function to create and join threads for matrix multiplication
void multiplyMatrices(int a[MAX][MAX], int b[MAX][MAX], int result[MAX][MAX]) {
    pthread_t threads[MAX];
    ThreadData threadData[MAX];

    // Creating threads, each computing one row of the result
    for (int i = 0; i < MAX; i++) {
        threadData[i].a = a;
        threadData[i].b = b;
        threadData[i].result = result;
        threadData[i].row = i;

        if (pthread_create(&threads[i], NULL, multiply, (void *)&threadData[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            exit(1);
        }
    }

    // Joining threads after they are done
    for (int i = 0; i < MAX; i++) {
        pthread_join(threads[i], NULL);
    }
}

// Function to print a matrix
void printMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random seed
    srand((unsigned int)time(NULL));

    // Create and fill two matrices with random values
    int a[MAX][MAX], b[MAX][MAX], result[MAX][MAX];

    printf("Matrix A:\n");
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            a[i][j] = rand() % 10;
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix B:\n");
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            b[i][j] = rand() % 10;
            printf("%d ", b[i][j]);
        }
        printf("\n");
    }

    // Perform the multiplication
    multiplyMatrices(a, b, result);

    // Print the result
    printf("\nResult of A x B:\n");
    printMatrix(result);

    return 0;
}