//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

int main() {
    int matrix[3][3] = {{1, 2, 3},
                        {4, 5, 6},
                        {7, 8, 9}};
    int row, col, sum = 0;
    
    printf("Original Matrix:\n");
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            printf("%d ", matrix[row][col]);
        }
        printf("\n");
    }
    
    printf("\nRow-wise Sum:\n");
    for (row = 0; row < 3; row++) {
        sum = 0;
        for (col = 0; col < 3; col++) {
            sum += matrix[row][col];
        }
        printf("Sum of Row %d: %d\n", row + 1, sum);
    }
    
    printf("\nColumn-wise Sum:\n");
    for (col = 0; col < 3; col++) {
        sum = 0;
        for (row = 0; row < 3; row++) {
            sum += matrix[row][col];
        }
        printf("Sum of Column %d: %d\n", col + 1, sum);
    }
    
    printf("\nDiagonal Sum:\n");
    sum = matrix[0][0] + matrix[1][1] + matrix[2][2];
    printf("Sum of Diagonal: %d\n", sum);
    
    printf("\nTranspose of Matrix:\n");
    int transpose[3][3] = {
        {matrix[0][0], matrix[0][1], matrix[0][2]},
        {matrix[1][0], matrix[1][1], matrix[1][2]},
        {matrix[2][0], matrix[2][1], matrix[2][2]}
    };
    
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            printf("%d ", transpose[row][col]);
        }
        printf("\n");
    }
    
    return 0;
}