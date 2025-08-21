//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Structure to define a romantic matrix
typedef struct {
    int rows;
    int cols;
    int data[MAX][MAX];
} RomanticMatrix;

// Function to create a matrix filled with random values
RomanticMatrix createRomanticMatrix(int rows, int cols) {
    RomanticMatrix matrix;
    matrix.rows = rows;
    matrix.cols = cols;
    
    srand(time(0)); // Seed for randomness
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix.data[i][j] = rand() % 100; // Fill with random data
        }
    }
    
    return matrix;
}

// Function to print the matrix with poetic flair
void printMatrix(RomanticMatrix matrix) {
    printf("Behold, my beloved matrix of %d rows and %d columns:\n", matrix.rows, matrix.cols);
    for (int i = 0; i < matrix.rows; i++) {
        for (int j = 0; j < matrix.cols; j++) {
            printf("%2d ", matrix.data[i][j]);
        }
        printf("\n");
    }
    printf("Each number a commitment, arranged with care.\n\n");
}

// Function to add two matrices
RomanticMatrix addMatrices(RomanticMatrix m1, RomanticMatrix m2) {
    if (m1.rows != m2.rows || m1.cols != m2.cols) {
        printf("Alas, my love, we cannot add these matrices; their sizes differ.\n");
        exit(1);
    }
    RomanticMatrix result;
    result.rows = m1.rows;
    result.cols = m1.cols;
    
    for (int i = 0; i < m1.rows; i++) {
        for (int j = 0; j < m1.cols; j++) {
            result.data[i][j] = m1.data[i][j] + m2.data[i][j];
        }
    }
    
    printf("Our hearts combine through the addition of these matrices:\n");
    return result;
}

// Function to multiply two matrices
RomanticMatrix multiplyMatrices(RomanticMatrix m1, RomanticMatrix m2) {
    if (m1.cols != m2.rows) {
        printf("Oh darling, our love cannot multiply; incompatible dimensions.\n");
        exit(1);
    }
    RomanticMatrix result;
    result.rows = m1.rows;
    result.cols = m2.cols;

    for (int i = 0; i < m1.rows; i++) {
        for (int j = 0; j < m2.cols; j++) {
            result.data[i][j] = 0; // Initialize on each iteration
            for (int k = 0; k < m1.cols; k++) {
                result.data[i][j] += m1.data[i][k] * m2.data[k][j];
            }
        }
    }

    printf("In a sweet embrace, our matrices combine to form:\n");
    return result;
}

// Function to transpose a matrix
RomanticMatrix transposeMatrix(RomanticMatrix m) {
    RomanticMatrix result;
    result.rows = m.cols;
    result.cols = m.rows;

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            result.data[j][i] = m.data[i][j];
        }
    }

    printf("With a tender touch, the matrix transposes:\n");
    return result;
}

// Main function to depict the romantic matrix journey
int main() {
    RomanticMatrix matrix1 = createRomanticMatrix(2, 2);
    RomanticMatrix matrix2 = createRomanticMatrix(2, 2);

    printMatrix(matrix1);
    printMatrix(matrix2);

    RomanticMatrix sum = addMatrices(matrix1, matrix2);
    printMatrix(sum);

    RomanticMatrix product = multiplyMatrices(matrix1, matrix2);
    printMatrix(product);

    RomanticMatrix transposed = transposeMatrix(matrix1);
    printMatrix(transposed);

    printf("Oh, my sweet matrix lover, our journey continues in every number,\n");
    printf("With each calculation, our bond grows stronger, forever intertwined in data.\n");

    return 0;
}