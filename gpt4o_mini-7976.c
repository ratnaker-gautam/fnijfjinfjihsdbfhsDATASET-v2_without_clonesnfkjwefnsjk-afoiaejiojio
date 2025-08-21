//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 21 // Size of the QR Code
#define MODULE 'X'
#define SPACE ' '

void initializeMatrix(char matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = SPACE;
        }
    }
}

// Function to recursively fill the QR code matrix
void fillMatrix(char matrix[SIZE][SIZE], int x, int y, int size) {
    if (size <= 0) return;

    // Fill the bounds with MODULE
    for (int i = 0; i < size; i++) {
        matrix[x][y + i] = MODULE;            // Fill top
        matrix[x + size - 1][y + i] = MODULE; // Fill bottom
        matrix[x + i][y] = MODULE;            // Fill left
        matrix[x + i][y + size - 1] = MODULE; // Fill right
    }

    // Recursive call dividing the size
    fillMatrix(matrix, x + 1, y + 1, size - 2);
}

// Function to display the QR code matrix
void displayMatrix(char matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    char qrMatrix[SIZE][SIZE];
    initializeMatrix(qrMatrix);

    // Start recursive filling
    fillMatrix(qrMatrix, 0, 0, SIZE);

    printf("Generated QR Code:\n");
    displayMatrix(qrMatrix);

    return 0;
}