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

// Define the sum and product matrices
int sum[3][3];
int product[3][3];

// Perform matrix addition
void add_matrices(int a[3][3], int b[3][3], int c[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            c[i][j] = a[i][j] + b[i][j];
        }
    }
}

// Perform matrix multiplication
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

// Print a matrix
void print_matrix(int a[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Add the matrices
    add_matrices(romeo, juliet, sum);

    // Multiply the matrices
    multiply_matrices(romeo, juliet, product);

    // Print the original matrices
    printf("Romeo:\n");
    print_matrix(romeo);
    printf("\nJuliet:\n");
    print_matrix(juliet);

    // Print the sum of the matrices
    printf("\nSum:\n");
    print_matrix(sum);

    // Print the product of the matrices
    printf("\nProduct:\n");
    print_matrix(product);

    return 0;
}