//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: random
#include <stdio.h>

#define SIZE 5
#define SWAP(a, b) {int temp = a; a = b; b = temp;}

void printMatrix(int matrix[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void transposeMatrix(int matrix[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = i + 1; j < SIZE; j++) {
            SWAP(matrix[i][j], matrix[j][i]);
        }
    }
}

void rotateMatrix(int matrix[][SIZE]) {
    transposeMatrix(matrix);
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE / 2; j++) {
            SWAP(matrix[i][j], matrix[i][SIZE - j - 1]);
        }
    }
}

int main() {
    int matrix[SIZE][SIZE] = {
        {1, 2, 3, 4, 5},
        {6, 7, 8, 9, 10},
        {11, 12, 13, 14, 15},
        {16, 17, 18, 19, 20},
        {21, 22, 23, 24, 25}
    };
    
    printf("Original Matrix:\n");
    printMatrix(matrix);
    
    rotateMatrix(matrix);
    
    printf("Rotated Matrix:\n");
    printMatrix(matrix);
    
    return 0;
}