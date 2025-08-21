//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void main() {

    // Create a 2D array to store the matrix
    int **arr = NULL;
    int rows, cols;

    // Get the number of rows and columns from the user
    printf("Enter the number of rows: ");
    scanf("%d", &rows);

    printf("Enter the number of columns: ");
    scanf("%d", &cols);

    // Allocate memory for the matrix
    arr = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        arr[i] = (int *)malloc(cols * sizeof(int));
    }

    // Get the matrix elements from the user
    printf("Enter the elements of the matrix: ");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &arr[i][j]);
        }
    }

    // Find the transpose of the matrix
    int **trans = NULL;
    trans = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        trans[i] = (int *)malloc(cols * sizeof(int));
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            trans[i][j] = arr[j][i];
        }
    }

    // Print the transpose of the matrix
    printf("The transpose of the matrix is: ");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", trans[i][j]);
        }
        printf("\n");
    }

    // Free the memory allocated for the matrix and its transpose
    for (int i = 0; i < rows; i++) {
        free(arr[i]);
    }
    free(arr);
    for (int i = 0; i < rows; i++) {
        free(trans[i]);
    }
    free(trans);

    return 0;
}