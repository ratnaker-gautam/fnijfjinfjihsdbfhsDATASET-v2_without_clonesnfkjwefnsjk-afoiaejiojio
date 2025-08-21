//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

typedef struct {
    double real;
    double imag;
} Complex;

Complex createComplex(double real, double imag) {
    Complex c;
    c.real = real;
    c.imag = imag;
    return c;
}

void displayMatrix(Complex matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j].imag >= 0)
                printf("(%.2f + %.2fi) ", matrix[i][j].real, matrix[i][j].imag);
            else
                printf("(%.2f - %.2fi) ", matrix[i][j].real, -matrix[i][j].imag);
        }
        printf("\n");
    }
}

Complex addComplex(Complex a, Complex b) {
    return createComplex(a.real + b.real, a.imag + b.imag);
}

Complex subtractComplex(Complex a, Complex b) {
    return createComplex(a.real - b.real, a.imag - b.imag);
}

Complex multiplyComplex(Complex a, Complex b) {
    return createComplex(a.real * b.real - a.imag * b.imag, 
                         a.real * b.imag + a.imag * b.real);
}

void randomizeMatrix(Complex matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    srand(time(NULL)); 
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double realPart = (double)(rand() % 21 - 10); // Random real number between -10 and 10
            double imagPart = (double)(rand() % 21 - 10); // Random imaginary number between -10 and 10
            matrix[i][j] = createComplex(realPart, imagPart);
        }
    }
}

void addMatrices(Complex a[MAX_SIZE][MAX_SIZE], Complex b[MAX_SIZE][MAX_SIZE], Complex result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = addComplex(a[i][j], b[i][j]);
        }
    }
}

void subtractMatrices(Complex a[MAX_SIZE][MAX_SIZE], Complex b[MAX_SIZE][MAX_SIZE], Complex result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = subtractComplex(a[i][j], b[i][j]);
        }
    }
}

void multiplyMatrices(Complex a[MAX_SIZE][MAX_SIZE], Complex b[MAX_SIZE][MAX_SIZE], Complex result[MAX_SIZE][MAX_SIZE], int rowsA, int colsA, int colsB) {
    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsB; j++) {
            result[i][j] = createComplex(0, 0); // Initialize result
            for (int k = 0; k < colsA; k++) {
                result[i][j] = addComplex(result[i][j], multiplyComplex(a[i][k], b[k][j]));
            }
        }
    }
}

int main() {
    Complex matrixA[MAX_SIZE][MAX_SIZE];
    Complex matrixB[MAX_SIZE][MAX_SIZE];
    Complex result[MAX_SIZE][MAX_SIZE];

    int rowsA, colsA, rowsB, colsB;

    // Define matrix sizes
    rowsA = 3; colsA = 3; // Matrix A is 3x3
    rowsB = 3; colsB = 3; // Matrix B is also 3x3

    printf("Matrix A:\n");
    randomizeMatrix(matrixA, rowsA, colsA);
    displayMatrix(matrixA, rowsA, colsA);
    
    printf("\nMatrix B:\n");
    randomizeMatrix(matrixB, rowsB, colsB);
    displayMatrix(matrixB, rowsB, colsB);

    printf("\nA + B:\n");
    addMatrices(matrixA, matrixB, result, rowsA, colsA);
    displayMatrix(result, rowsA, colsA);

    printf("\nA - B:\n");
    subtractMatrices(matrixA, matrixB, result, rowsA, colsA);
    displayMatrix(result, rowsA, colsA);

    printf("\nA * B:\n");
    multiplyMatrices(matrixA, matrixB, result, rowsA, colsA, colsB);
    displayMatrix(result, rowsA, colsB);  // Note: Result dimensions will depend on multiplication rules!

    return 0;
}