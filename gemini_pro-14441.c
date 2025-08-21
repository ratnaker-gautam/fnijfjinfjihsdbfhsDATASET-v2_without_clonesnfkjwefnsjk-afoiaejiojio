//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Declare the two matrices
    int matrix1[2][2] = {
        {1, 2},
        {3, 4}
    };

    int matrix2[2][2] = {
        {5, 6},
        {7, 8}
    };
    
    int matrix3[2][2];
    int i, j, k;
    
	// Multiply two matrices.
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            matrix3[i][j] = 0;
            for (k = 0; k < 2; k++) {
                matrix3[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
	
	printf("Resultant matrix:\n");
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            printf("%d ", matrix3[i][j]);
        }
        printf("\n");
    }
	
	// Transpose matrix1
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            matrix1[i][j] = matrix1[j][i];
        }
    }
    
    // Print the transpose of matrix1
    printf("Transpose of matrix1:\n");
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            printf("%d ", matrix1[i][j]);
        }
        printf("\n");
    }

    return 0;
}