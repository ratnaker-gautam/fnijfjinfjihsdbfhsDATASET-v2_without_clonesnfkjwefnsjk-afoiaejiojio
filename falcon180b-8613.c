//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void generateRandomMatrix(int matrix[SIZE][SIZE]) {
    srand(time(NULL));

    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

void printMatrix(int matrix[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void transposeMatrix(int matrix[SIZE][SIZE]) {
    int newMatrix[SIZE][SIZE];

    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            newMatrix[j][i] = matrix[i][j];
        }
    }

    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            matrix[i][j] = newMatrix[i][j];
        }
    }
}

int main() {
    int matrix[SIZE][SIZE];

    generateRandomMatrix(matrix);
    printf("Original Matrix:\n");
    printMatrix(matrix);

    transposeMatrix(matrix);
    printf("\nTransposed Matrix:\n");
    printMatrix(matrix);

    return 0;
}