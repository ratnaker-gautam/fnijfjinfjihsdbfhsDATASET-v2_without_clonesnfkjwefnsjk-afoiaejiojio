//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MATRIX_SIZE 3

// Function to print the matrix
void printMatrix(double **matrix, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%lf ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to invert a matrix using Gaussian elimination
int invertMatrix(double **matrix, double **inverse, int size) {
    double temp;

    // Create an augmented matrix
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            inverse[i][j] = (i == j) ? 1.0 : 0.0; // Identity matrix
        }
    }
    
    for (int i = 0; i < size; i++) {
        // Search for maximum in this column
        double maxEl = fabs(matrix[i][i]);
        int maxRow = i;
        for (int k = i + 1; k < size; k++) {
            if (fabs(matrix[k][i]) > maxEl) {
                maxEl = fabs(matrix[k][i]);
                maxRow = k;
            }
        }

        // Swap maximum row with the current row
        for (int k = i; k < size; k++) {
            double tmp = matrix[maxRow][k];
            matrix[maxRow][k] = matrix[i][k];
            matrix[i][k] = tmp;
        }
        for (int k = 0; k < size; k++) {
            double tmp = inverse[maxRow][k];
            inverse[maxRow][k] = inverse[i][k];
            inverse[i][k] = tmp;
        }

        // Check for singularity
        if (fabs(matrix[i][i]) < 1e-12) {
            fprintf(stderr, "Matrix is singular, cannot invert!\n");
            return -1; // Error code for singular matrix
        }

        // Make the pivot element 1
        temp = matrix[i][i];
        for (int j = i; j < size; j++)
            matrix[i][j] /= temp;
        for (int j = 0; j < size; j++)
            inverse[i][j] /= temp;

        // Make all rows below this one 0 in current column
        for (int k = 0; k < size; k++) {
            if (k != i) {
                temp = matrix[k][i];
                for (int j = i; j < size; j++)
                    matrix[k][j] -= matrix[i][j] * temp;
                for (int j = 0; j < size; j++)
                    inverse[k][j] -= inverse[i][j] * temp;
            }
        }
    }
    return 0; // Success
}

// Allocate memory for a 2D array
double** allocateMatrix(int size) {
    double **matrix = malloc(size * sizeof(double*));
    if (!matrix) {
        fprintf(stderr, "Memory allocation failed for matrix!\n");
        return NULL; // Return NULL on failure
    }
    for (int i = 0; i < size; i++) {
        matrix[i] = malloc(size * sizeof(double));
        if (!matrix[i]) {
            fprintf(stderr, "Memory allocation failed for row %d!\n", i);
            for (int k = 0; k < i; k++) {
                free(matrix[k]); // Free already allocated rows
            }
            free(matrix); // Free the matrix pointer
            return NULL; // Return NULL on failure
        }
    }
    return matrix; // Return the allocated matrix
}

// Free allocated matrix memory
void freeMatrix(double **matrix, int size) {
    for (int i = 0; i < size; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

// Main function
int main() {
    double **matrix = allocateMatrix(MATRIX_SIZE);
    double **inverse = allocateMatrix(MATRIX_SIZE);
    if (!matrix || !inverse) {
        fprintf(stderr, "Failed to allocate memory for matrices.\n");
        return EXIT_FAILURE; // Exit if matrix allocation failed
    }

    // Initialize the matrix with some values
    matrix[0][0] = 4; matrix[0][1] = 7; matrix[0][2] = 2;
    matrix[1][0] = 3; matrix[1][1] = 5; matrix[1][2] = 1;
    matrix[2][0] = 2; matrix[2][1] = 6; matrix[2][2] = 3;

    printf("Original Matrix:\n");
    printMatrix(matrix, MATRIX_SIZE);

    // Attempt to invert the matrix
    if (invertMatrix(matrix, inverse, MATRIX_SIZE) == 0) {
        printf("Inverse Matrix:\n");
        printMatrix(inverse, MATRIX_SIZE);
    }

    // Free memory
    freeMatrix(matrix, MATRIX_SIZE);
    freeMatrix(inverse, MATRIX_SIZE);

    return 0;
}