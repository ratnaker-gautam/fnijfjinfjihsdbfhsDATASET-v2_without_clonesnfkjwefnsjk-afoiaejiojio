//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define ROWS_A 2
#define COLS_A 3
#define ROWS_B 3
#define COLS_B 2
#define ROWS_C ROWS_A
#define COLS_C COLS_B

typedef struct {
    int (*A)[COLS_A];
    int (*B)[COLS_B];
    int (*C)[COLS_C];
    int row;
} MatrixData;

void *multiply_row(void *arg) {
    MatrixData *data = (MatrixData *)arg;
    for (int j = 0; j < COLS_B; j++) {
        data->C[data->row][j] = 0;
        for (int k = 0; k < COLS_A; k++) {
            data->C[data->row][j] += data->A[data->row][k] * data->B[k][j];
        }
    }
    pthread_exit(NULL);
}

void print_matrix(int (*matrix)[COLS_C], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize matrices A and B
    int A[ROWS_A][COLS_A] = {
        {1, 2, 3},
        {4, 5, 6}
    };

    int B[ROWS_B][COLS_B] = {
        {7, 8},
        {9, 10},
        {11, 12}
    };

    // Result matrix C
    int C[ROWS_C][COLS_C];

    pthread_t threads[ROWS_A];
    MatrixData thread_data[ROWS_A];

    // Create threads to compute the product of A and B
    for (int i = 0; i < ROWS_A; i++) {
        thread_data[i].A = A;
        thread_data[i].B = B;
        thread_data[i].C = C;
        thread_data[i].row = i;

        // Create a thread for each row of the result matrix
        if (pthread_create(&threads[i], NULL, multiply_row, (void *)&thread_data[i])) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < ROWS_A; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the result matrix C
    printf("Result Matrix C:\n");
    print_matrix(C, ROWS_C, COLS_C);

    // Completion message
    printf("Matrix multiplication completed successfully.\n");

    return 0;
}