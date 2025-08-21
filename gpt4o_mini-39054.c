//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 5

void printMatrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("Matrix of Awesomeness:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void matrixAddition(int a[MAX_SIZE][MAX_SIZE], int b[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("Grenade and Potato are ADDING their matrices...\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
    printf("They successfully made a Tasty Matrix:\n");
}

void matrixMultiplication(int a[MAX_SIZE][MAX_SIZE], int b[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rowsA, int colsA, int rowsB, int colsB) {
    printf("Grenade is multiplying matrices, while Potato adds some butter!\n");
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            result[i][j] = 0;  // Start with a clean plate
            for (int k = 0; k < colsA; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    printf("They ended up with a Spicy Matrix:\n");
}

void fillMatrixWithRandom(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    printf("Collecting random ingredients for the matrix...\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 10; // Random numbers between 0-9
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    int a[MAX_SIZE][MAX_SIZE], b[MAX_SIZE][MAX_SIZE], result[MAX_SIZE][MAX_SIZE];
    int rowsA = 3, colsA = 3, rowsB = 3, colsB = 3;

    fillMatrixWithRandom(a, rowsA, colsA);
    fillMatrixWithRandom(b, rowsB, colsB);
    
    printMatrix(a, rowsA, colsA);
    printMatrix(b, rowsB, colsB);

    matrixAddition(a, b, result, rowsA, colsA);
    printMatrix(result, rowsA, colsA);

    matrixMultiplication(a, b, result, rowsA, colsA, rowsB, colsB);
    printMatrix(result, rowsA, colsB);

    printf("Grenade and Potato retreat to the kitchen to invent a new recipe...\n");
    
    // Wait for a moment, they're having a culinary debate
    printf("Waiting for Grenade and Potato to solve their kitchen disaster...\n");
    for (int i = 0; i < 5; i++) {
        printf(". ");
        sleep(1); // Dramatic pause for effect
    }
    printf("\nMaybe they should stick to simple tasks...\n");

    return 0;
}