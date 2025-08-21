//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the QR code size
#define QR_SIZE 21

// Define the QR code data structure
typedef struct {
    int x;
    int y;
    bool isBlack;
} QRCode;

// Function to print the QR code
void printQRCode(QRCode qrCode, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (qrCode.isBlack && (i == qrCode.x && j == qrCode.y)) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

// Function to generate a QR code from a string
void generateQRCode(char* input, QRCode* qrCode) {
    // Initialize the QR code
    qrCode->x = 0;
    qrCode->y = 0;
    qrCode->isBlack = false;

    // Calculate the QR code size
    int size = strlen(input) * 4 + 17;

    // Generate the QR code
    int i = 0;
    while (i < size) {
        int j = 0;
        while (j < size) {
            if (i % 2 == 0 && j % 2 == 0) {
                // Black module
                qrCode->isBlack = true;
            } else {
                // White module
                qrCode->isBlack = false;
            }
            qrCode->x = i;
            qrCode->y = j;
            i++;
            j++;
        }
        i++;
    }
}

// Main function
int main() {
    char* input = "Romeo, take me somewhere we can be alone. I'll be waiting; all that's left to do is run. - Juliet";
    QRCode qrCode;

    // Generate the QR code from the input string
    generateQRCode(input, &qrCode);

    // Print the QR code
    printQRCode(qrCode, QR_SIZE);

    return 0;
}