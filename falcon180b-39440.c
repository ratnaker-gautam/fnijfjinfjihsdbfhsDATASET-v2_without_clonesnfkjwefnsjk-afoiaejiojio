//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

// Function to initialize matrix with random values
void init_matrix(int arr[][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            arr[i][j] = rand() % 100;
        }
    }
}

// Function to print matrix
void print_matrix(int arr[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

// Function to transpose matrix
void transpose_matrix(int arr[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int temp = arr[i][j];
            arr[i][j] = arr[j][i];
            arr[j][i] = temp;
        }
    }
}

// Function to multiply matrices
void multiply_matrices(int arr1[][COLS], int arr2[][COLS], int res[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            res[i][j] = 0;
            for (int k = 0; k < COLS; k++) {
                res[i][j] += arr1[i][k] * arr2[k][j];
            }
        }
    }
}

int main() {
    int arr1[ROWS][COLS], arr2[ROWS][COLS], res[ROWS][COLS];

    // Initialize matrices with random values
    init_matrix(arr1);
    init_matrix(arr2);

    // Print matrices
    printf("Matrix 1:\n");
    print_matrix(arr1);
    printf("Matrix 2:\n");
    print_matrix(arr2);

    // Transpose matrices
    transpose_matrix(arr1);
    transpose_matrix(arr2);

    // Print transposed matrices
    printf("Transposed Matrix 1:\n");
    print_matrix(arr1);
    printf("Transposed Matrix 2:\n");
    print_matrix(arr2);

    // Multiply matrices
    multiply_matrices(arr1, arr2, res);

    // Print result matrix
    printf("Result Matrix:\n");
    print_matrix(res);

    return 0;
}