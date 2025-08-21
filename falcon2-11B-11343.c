//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Define a matrix of size 3x3
    int matrix[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    
    // Print the original matrix
    printf("Original matrix:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    
    // Transpose the matrix
    int transposed[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
    
    // Print the transposed matrix
    printf("Transposed matrix:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", transposed[i][j]);
        }
        printf("\n");
    }
    
    // Calculate the sum of each row
    int sum_row[3];
    for (int i = 0; i < 3; i++) {
        sum_row[i] = 0;
        for (int j = 0; j < 3; j++) {
            sum_row[i] += matrix[i][j];
        }
    }
    
    // Print the sum of each row
    printf("Sum of each row:\n");
    for (int i = 0; i < 3; i++) {
        printf("Row %d: %d\n", i+1, sum_row[i]);
    }
    
    // Calculate the sum of each column
    int sum_col[3];
    for (int i = 0; i < 3; i++) {
        sum_col[i] = 0;
        for (int j = 0; j < 3; j++) {
            sum_col[i] += matrix[j][i];
        }
    }
    
    // Print the sum of each column
    printf("Sum of each column:\n");
    for (int i = 0; i < 3; i++) {
        printf("Column %d: %d\n", i+1, sum_col[i]);
    }
    
    return 0;
}