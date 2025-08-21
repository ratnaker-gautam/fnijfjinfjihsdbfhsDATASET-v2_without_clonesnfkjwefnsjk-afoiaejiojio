//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

// Function to initialize the matrix with random numbers
void init_matrix(int mat[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            mat[i][j] = rand() % 100;
        }
    }
}

// Function to print the matrix
void print_matrix(int mat[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

// Function to transpose the matrix
void transpose_matrix(int mat[ROWS][COLS]) {
    int trans[COLS][ROWS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            trans[j][i] = mat[i][j];
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            mat[i][j] = trans[i][j];
        }
    }
}

// Function to calculate the sum of elements in the matrix
int sum_matrix(int mat[ROWS][COLS]) {
    int sum = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            sum += mat[i][j];
        }
    }
    return sum;
}

int main() {
    int mat[ROWS][COLS];
    init_matrix(mat);
    printf("The original matrix:\n");
    print_matrix(mat);
    transpose_matrix(mat);
    printf("The transposed matrix:\n");
    print_matrix(mat);
    int sum = sum_matrix(mat);
    printf("The sum of elements in the matrix is: %d\n", sum);
    return 0;
}