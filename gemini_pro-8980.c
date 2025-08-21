//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// The matrix of dreams
int matrixA[100][100], matrixB[100][100], result[100][100];

// The main event: Matrix Multiplication Mayhem
void multiplyMatrices(int rowsA, int colsA, int colsB) {
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            result[i][j] = 0;
            for (int k = 0; k < colsA; k++) {
                result[i][j] += matrixA[i][k] * matrixB[k][j];
            }
            // A touch of humor never hurt anyone
            if (result[i][j] > 999) {
                printf("Holy guacamole! This number is off the charts!\n");
            }
        }
    }
}

int main() {
    // Time to get random and silly!
    srand(42); // Why 42? Because it's the answer to everything, silly!

    // Let's create two matrices that will make you chuckle
    int rowsA = rand() % 10; // Random number of rows for the first matrix
    int colsA = rand() % 10; // Random number of columns for the first matrix
    int colsB = rand() % 10; // Random number of columns for the second matrix

    // Now, let's fill these babies up with some truly peculiar numbers!
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsA; j++) {
            matrixA[i][j] = rand() % 100; // Random numbers up to 100 for matrix A
        }
    }

    for (int i = 0; i < colsA; i++) {
        for (int j = 0; j < colsB; j++) {
            matrixB[i][j] = rand() % 100; // Random numbers up to 100 for matrix B
        }
    }

    // Brace yourself for the main show: Matrix Multiplication!
    multiplyMatrices(rowsA, colsA, colsB);

    // Let's display the results of our hilarious adventure
    printf("Ta-da! The product of these whacky matrices:\n");
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            printf("%d ", result[i][j]); // Look at those silly numbers dance!
        }
        printf("\n");
    }

    // And now, for some witty banter:
    int trace = 0;
    for (int i = 0; i < rowsA; i++) {
        trace += result[i][i];
    }

    if (trace == 0) {
        printf("Well, well, well! The trace of our result is as exciting as a sloth on a rainy day.\n");
    } else if (trace > 1000) {
        printf("Holy moly! Our trace is so big, it needs its own ZIP code!\n");
    } else {
        printf("The trace is... well, just okay. Not too shabby, not too exciting either.\n");
    }

    return 0; // May your arrays always be filled with laughter
}