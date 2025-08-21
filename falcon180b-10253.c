//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 40

// Function to initialize the matrix with random values
void init_matrix(int matrix[MAX_ROWS][MAX_COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
}

// Function to print the matrix in a decentralized style
void print_matrix(int matrix[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to transpose the matrix
void transpose_matrix(int matrix[MAX_ROWS][MAX_COLS], int transpose[MAX_COLS][MAX_ROWS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            transpose[j][i] = matrix[i][j];
        }
    }
}

int main() {
    int matrix[MAX_ROWS][MAX_COLS], transpose[MAX_COLS][MAX_ROWS];

    // Initialize the matrix with random values
    init_matrix(matrix);

    // Print the original matrix
    printf("Original Matrix:\n");
    print_matrix(matrix);

    // Transpose the matrix
    transpose_matrix(matrix, transpose);

    // Print the transposed matrix
    printf("\nTransposed Matrix:\n");
    print_matrix(transpose);

    return 0;
}