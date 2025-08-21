//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 21 // Size of QR Code (21x21 for simplicity)

void initializeMatrix(char matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = ' ';
        }
    }
}

void drawBorder(char matrix[SIZE][SIZE], int size) {
    for (int i = 0; i < size; i++) {
        matrix[0][i] = matrix[size - 1][i] = '#'; // Top and bottom borders
        matrix[i][0] = matrix[i][size - 1] = '#'; // Left and right borders
    }
}

void drawModule(char matrix[SIZE][SIZE], int rowStart, int colStart, int size) {
    for (int i = rowStart; i < rowStart + size; i++) {
        for (int j = colStart; j < colStart + size; j++) {
            matrix[i][j] = '#';
        }
    }
}

void recursiveQR(char matrix[SIZE][SIZE], int rowStart, int colStart, int size) {
    if (size < 2) return; // Base case: Stop if size is less than 2
    
    int newSize = size / 2;

    // Draw a module in each quarter
    drawModule(matrix, rowStart, colStart, newSize);
    drawModule(matrix, rowStart + newSize, colStart, newSize);
    drawModule(matrix, rowStart, colStart + newSize, newSize);
    drawModule(matrix, rowStart + newSize, colStart + newSize, newSize);

    // Recur for the divided sizes
    recursiveQR(matrix, rowStart, colStart, newSize);
    recursiveQR(matrix, rowStart + newSize, colStart, newSize);
    recursiveQR(matrix, rowStart, colStart + newSize, newSize);
    recursiveQR(matrix, rowStart + newSize, colStart + newSize, newSize);
}

void printQR(char matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            putchar(matrix[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char qrMatrix[SIZE][SIZE];
    initializeMatrix(qrMatrix);
    
    drawBorder(qrMatrix, SIZE);
    
    // Start the recursive drawing from the inner section of the QR grid
    recursiveQR(qrMatrix, 1, 1, SIZE - 2);
    
    printQR(qrMatrix);
    
    return 0;
}