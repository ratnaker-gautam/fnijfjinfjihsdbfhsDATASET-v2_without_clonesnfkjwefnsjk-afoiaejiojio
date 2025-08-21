//GPT-4o-mini DATASET v1.0 Category: Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MIN 0
#define MAX 100

void initializeMatrix(int matrix[SIZE][SIZE]) {
    srand(time(0)); // Seed for random number generation
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = MIN + rand() % (MAX - MIN + 1); // Assign random values
        }
    }
}

void printMatrix(int matrix[SIZE][SIZE]) {
    printf("\nMatrix:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int findMax(int matrix[SIZE][SIZE], int *row, int *column) {
    int max = matrix[0][0];
    *row = 0;
    *column = 0;
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (matrix[i][j] > max) {
                max = matrix[i][j];
                *row = i;
                *column = j;
            }
        }
    }
    return max;
}

void transposeMatrix(int matrix[SIZE][SIZE]) {
    int temp;
    for (int i = 0; i < SIZE; i++) {
        for (int j = i + 1; j < SIZE; j++) {
            temp = matrix[i][j];
            matrix[i][j] = matrix[j][i];
            matrix[j][i] = temp;
        }
    }
}

int main() {
    int matrix[SIZE][SIZE];
    int row, column;

    initializeMatrix(matrix);
    printMatrix(matrix);

    int maxValue = findMax(matrix, &row, &column);
    printf("Maximum Value: %d found at position (%d, %d)\n", maxValue, row, column);

    transposeMatrix(matrix);
    printf("Transposed Matrix:\n");
    printMatrix(matrix);

    printf("Press ENTER to exit...");
    while ((getchar()) != '\n'); // Wait for the user to press ENTER

    return 0;
}