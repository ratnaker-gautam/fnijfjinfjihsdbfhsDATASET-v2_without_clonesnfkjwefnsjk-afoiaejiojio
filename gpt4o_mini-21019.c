//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define QR_CODE_VERSION 1  // Fixed version for simplicity
#define QR_CODE_SIZE (21)   // Fixed size for Version 1 QR code
#define MAX_DATA_LENGTH (25) // Max length of input data for version 1

// QR Code modules matrix
uint8_t qrCode[QR_CODE_SIZE][QR_CODE_SIZE] = {0};

// Function to initialize the QR Code matrix
void initializeQrCode() {
    for (int i = 0; i < QR_CODE_SIZE; i++) {
        for (int j = 0; j < QR_CODE_SIZE; j++) {
            qrCode[i][j] = 0; // default to empty
        }
    }
}

// Function to add finder patterns to the QR Code
void addFinderPatterns() {
    // Define finder pattern (7x7)
    int finderPattern[7][7] = {
        {1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 1, 0, 1},
        {1, 0, 1, 1, 1, 0, 1},
        {1, 0, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1}
    };

    for (int x = 0; x < 7; x++) {
        for (int y = 0; y < 7; y++) {
            qrCode[x][y] = finderPattern[x][y];
            qrCode[x][QR_CODE_SIZE - 1 - y] = finderPattern[x][y];
            qrCode[QR_CODE_SIZE - 1 - x][y] = finderPattern[x][y];
        }
    }
}

// Function to add timing patterns
void addTimingPatterns() {
    for (int i = 8; i < QR_CODE_SIZE - 8; i++) {
        qrCode[6][i] = i % 2; // horizontal timing pattern
        qrCode[i][6] = i % 2; // vertical timing pattern
    }
}

// Function to encode data into the QR Code (simple encoding for demo)
void encodeData(const char *data) {
    int length = strlen(data);
    if (length > MAX_DATA_LENGTH) {
        fprintf(stderr, "Data exceeds capacity for Version 1 QR Code.\n");
        exit(EXIT_FAILURE);
    }

    // Encode data into the QR code using a basic pattern
    for (int i = 0; i < length; i++) {
        int bit = (data[i] % 2);
        qrCode[i / 5 + 8][(i % 5) + 8] = bit; // Place encoded data in a simple grid
    }
}

// Function to print the QR Code
void printQrCode() {
    for (int i = 0; i < QR_CODE_SIZE; i++) {
        for (int j = 0; j < QR_CODE_SIZE; j++) {
            if (qrCode[i][j]) {
                printf("██"); // Filled module
            } else {
                printf("  "); // Empty module
            }
        }
        printf("\n");
    }
}

// Function to generate the QR Code based on data
void generateQrCode(const char *data) {
    initializeQrCode();
    addFinderPatterns();
    addTimingPatterns();
    encodeData(data);
}

int main(void) {
    char data[MAX_DATA_LENGTH + 1];

    printf("Welcome to the Visionary QR Code Generator!\n");
    printf("Enter your data (max 25 characters): ");
    fgets(data, sizeof(data), stdin);
    data[strcspn(data, "\n")] = 0; // Remove new-line character

    generateQrCode(data);
    printf("\nGenerated QR Code:\n");
    printQrCode();

    return 0;
}