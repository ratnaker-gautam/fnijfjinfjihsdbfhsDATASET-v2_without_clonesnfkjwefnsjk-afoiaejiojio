//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define QRSIZE 21 // Size of the QR Code (21x21 for version 1)

// Function to print the QR code
void printQRCode(int qrCode[QRSIZE][QRSIZE]) {
    for (int i = 0; i < QRSIZE; i++) {
        for (int j = 0; j < QRSIZE; j++) {
            if (qrCode[i][j] == 1) {
                printf("##");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Function to initialize the QR code grid
void initQRCode(int qrCode[QRSIZE][QRSIZE]) {
    for (int i = 0; i < QRSIZE; i++) {
        for (int j = 0; j < QRSIZE; j++) {
            qrCode[i][j] = 0; // Initialize to 0 (white)
        }
    }
}

// Function to add the finder pattern
void addFinderPattern(int qrCode[QRSIZE][QRSIZE], int x, int y) {
    for (int i = -1; i <= 7; i++) {
        for (int j = -1; j <= 7; j++) {
            if ((i >= 0 && i <= 6 && (j == 0 || j == 6)) || (j >= 0 && j <= 6 && (i == 0 || i == 6)) || (i >= 2 && i <= 4 && j >= 2 && j <= 4)) {
                qrCode[y + i][x + j] = 1; // Set black modules
            } 
        }
    }
}

// Function to build a simple QR Code
void buildSimpleQRCode(int qrCode[QRSIZE][QRSIZE], const char* data) {
    // Add finder patterns to three corners of the QR code
    addFinderPattern(qrCode, 0, 0);
    addFinderPattern(qrCode, 0, QRSIZE-7);
    addFinderPattern(qrCode, QRSIZE-7, 0);

    // Add simple data encoding (borders)
    for (int i = 0; i < QRSIZE; i++) {
        qrCode[0][i] = 1;     // Top border
        qrCode[i][0] = 1;     // Left border
        qrCode[QRSIZE-1][i] = 1; // Bottom border
        qrCode[i][QRSIZE-1] = 1; // Right border
    }

    // Place the input data in the center
    int startX = 7;  // Starting point for data
    int startY = 7; 
    int index = 0;
    while (data[index] != '\0' && index < 5) { // Limited to five characters for simplicity
        qrCode[startY][startX + index] = 1; // Store data as black squares
        index++;
    }
}

// Main function
int main() {
    int qrCode[QRSIZE][QRSIZE];
    
    // Initialize the QR code
    initQRCode(qrCode);

    // Example data
    const char* data = "Hello";
    
    // Build the QR code with the example data
    buildSimpleQRCode(qrCode, data);

    // Print the generated QR code
    printf("Generated QR Code:\n");
    printQRCode(qrCode);

    return 0;
}