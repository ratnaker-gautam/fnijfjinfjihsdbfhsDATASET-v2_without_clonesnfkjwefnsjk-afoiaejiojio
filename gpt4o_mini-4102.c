//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

// Constants to define QR version and its size
#define QR_VERSION 1
#define QR_SIZE 21

// QR code data structure
typedef struct {
    bool modules[QR_SIZE][QR_SIZE];
} QRCode;

// Function prototypes
void initializeQRCode(QRCode *qr);
void addFinderPatterns(QRCode *qr);
void addTimingPatterns(QRCode *qr);
void addAlignmentPattern(QRCode *qr);
void printQRCode(const QRCode *qr);

int main() {
    QRCode qrCode;
    const char *data = "Hello, World!"; // Data to encode (a simple example)

    printf("Generating a QR code for data: %s\n", data);
    
    initializeQRCode(&qrCode);
    addFinderPatterns(&qrCode);
    addTimingPatterns(&qrCode);
    addAlignmentPattern(&qrCode);
    
    printQRCode(&qrCode);

    return 0;
}

// Initialize the QR Code structure with false values (empty modules)
void initializeQRCode(QRCode *qr) {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            qr->modules[i][j] = false;
        }
    }
}

// Add finder patterns to the QR Code (the three corner squares)
void addFinderPatterns(QRCode *qr) {
    for (int row = 0; row < 7; row++) {
        for (int col = 0; col < 7; col++) {
            // Finder pattern at top-left corner
            if ((row == 0 || row == 6 || col == 0 || col == 6) || (row >= 2 && row <= 4 && col >= 2 && col <= 4)) {
                qr->modules[row][col] = true;
            }
            // Finder pattern at top-right corner
            if ((row == 0 || row == 6 || col == 14 || col == 20) || (row >= 2 && row <= 4 && col >= 14 && col <= 16)) {
                qr->modules[row][col + 14] = true;
            }
            // Finder pattern at bottom-left corner
            if ((row == 14 || row == 20 || col == 0 || col == 6) || (row >= 14 && row <= 16 && col >= 2 && col <= 4)) {
                qr->modules[row + 14][col] = true;
            }
        }
    }
}

// Add timing patterns (alternate dark/light modules) between finder patterns
void addTimingPatterns(QRCode *qr) {
    for (int i = 8; i < 14; i++) {
        qr->modules[6][i] = (i % 2 == 0); // Horizontal timing pattern
        qr->modules[i][6] = (i % 2 == 0); // Vertical timing pattern
    }
}

// Add alignment pattern (for QR Version 1, a single alignment pattern)
void addAlignmentPattern(QRCode *qr) {
    // Simple static position for alignment 
    int alignRow = 16, alignCol = 16;
    for (int row = -1; row <= 1; row++) {
        for (int col = -1; col <= 1; col++) {
            if (abs(row) == 1 || abs(col) == 1 || (row == 0 && col == 0)) {
                qr->modules[alignRow + row][alignCol + col] = true; // Placement of alignment pattern
            }
        }
    }
}

// Print the generated QR Code to the console
void printQRCode(const QRCode *qr) {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            if (qr->modules[i][j]) {
                printf("██"); // Dark module
            } else {
                printf("  "); // Light module
            }
        }
        printf("\n");
    }
}