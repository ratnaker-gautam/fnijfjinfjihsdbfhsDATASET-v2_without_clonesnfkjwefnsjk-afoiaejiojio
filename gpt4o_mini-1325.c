//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 512  // Define the size of the matrices

// Fun function to fill the matrix with random numbers
void fillMatrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 100;  // Fill with random integers from 0 to 99
        }
    }
}

// Cheerful function to print the matrix
void printMatrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Performance-critical function for matrix multiplication
void multiplyMatrices(int first[SIZE][SIZE], int second[SIZE][SIZE], int result[SIZE][SIZE]) {
    // We could use OpenMP or other libraries for parallelism, but let's keep it simple
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result[i][j] = 0; // Initialize result at (i, j)
            for (int k = 0; k < SIZE; k++) {
                result[i][j] += first[i][k] * second[k][j]; // Multiply and accumulate
            }
        }
    }
}

int main() {
    // Seed for the random number generator
    srand(time(NULL));

    int firstMatrix[SIZE][SIZE];
    int secondMatrix[SIZE][SIZE];
    int resultMatrix[SIZE][SIZE];

    printf("🎉 Welcome to the Magical Matrix Multiplier! Let's have some fun! 🎉\n");

    // Fill the matrices with joyful random numbers
    fillMatrix(firstMatrix);
    fillMatrix(secondMatrix);

    // Uncomment the line below to view the matrices
    // printf("First Matrix:\n"); printMatrix(firstMatrix);
    // printf("Second Matrix:\n"); printMatrix(secondMatrix);

    // Start the cheerfully timed multiplication
    clock_t start = clock();
    multiplyMatrices(firstMatrix, secondMatrix, resultMatrix);
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;  // Calculate time taken
    printf("✨ Multiplication completed in %.5f seconds! ✨\n", time_taken);

    // Uncomment the line below to view the resulting matrix
    // printf("Result Matrix:\n"); printMatrix(resultMatrix);

    printf("🎊 Thank you for using the Magical Matrix Multiplier! Have a great day! 🎊\n");
    return 0;
}