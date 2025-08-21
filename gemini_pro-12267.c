//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the Romeo and Juliet matrices
int romeo[3][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
};

int juliet[3][3] = {
    {10, 11, 12},
    {13, 14, 15},
    {16, 17, 18}
};

// Define the function to add two matrices
void add_matrices(int a[3][3], int b[3][3], int c[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            c[i][j] = a[i][j] + b[i][j];
        }
    }
}

// Define the function to subtract two matrices
void subtract_matrices(int a[3][3], int b[3][3], int c[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            c[i][j] = a[i][j] - b[i][j];
        }
    }
}

// Define the function to multiply two matrices
void multiply_matrices(int a[3][3], int b[3][3], int c[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            c[i][j] = 0;
            for (int k = 0; k < 3; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Define the main function
int main() {
    // Declare the matrix to store the result
    int result[3][3];

    // Add the two matrices
    add_matrices(romeo, juliet, result);

    // Print the result
    printf("The sum of Romeo and Juliet is:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    // Subtract the two matrices
    subtract_matrices(romeo, juliet, result);

    // Print the result
    printf("The difference of Romeo and Juliet is:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    // Multiply the two matrices
    multiply_matrices(romeo, juliet, result);

    // Print the result
    printf("The product of Romeo and Juliet is:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    return 0;
}