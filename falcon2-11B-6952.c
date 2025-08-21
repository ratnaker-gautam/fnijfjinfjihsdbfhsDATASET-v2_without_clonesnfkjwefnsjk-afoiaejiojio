//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int n = 3; // size of the matrix
    int i, j, k;
    int matrix[n][n]; // declare a 2D array to hold the matrix
    
    // initialize the matrix with random values between 0 and 9
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
    
    // print the matrix
    printf("Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    
    // transpose the matrix
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            matrix[j][i] = matrix[i][j];
        }
    }
    
    // print the transposed matrix
    printf("\nTransposed Matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    
    // compute the determinant of the matrix
    double det = 0;
    for (k = 0; k < n; k++) {
        det += (matrix[0][k] * matrix[1][k] * matrix[2][k]) -
                (matrix[0][k] * matrix[1][k] * matrix[2][k]) -
                (matrix[0][k] * matrix[1][k] * matrix[2][k]);
    }
    
    // print the determinant
    printf("\nDeterminant: %.2lf\n", det);
    
    return 0;
}