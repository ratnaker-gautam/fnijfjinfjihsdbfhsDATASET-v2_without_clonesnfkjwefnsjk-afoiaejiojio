//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QR_VERSION 1
#define QR_SIZE 21 // QR code size for version 1
#define BLACK 1
#define WHITE 0

// QR code matrix
int qrCode[QR_SIZE][QR_SIZE];

// Function to initialize the QR code matrix
void initializeQRCode() {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            qrCode[i][j] = WHITE; // Set all modules to white
        }
    }
}

// Function to draw the QR code format (finder patterns)
void drawFinderPatterns() {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if ((i == 0 || i == 6 || j == 0 || j == 6 || (i >= 2 && i <= 4 && j >= 2 && j <= 4))) {
                qrCode[i][j] = BLACK; // Finder patterns
                qrCode[i][QR_SIZE - 1 - j] = BLACK;
                qrCode[QR_SIZE - 1 - i][j] = BLACK;
            }
        }
    }
}

// Function to encode a string into a simple binary format
void encodeData(const char *data) {
    int len = strlen(data);
    for (int i = 0; i < len; i++) {
        int val = data[i];
        for (int j = 0; j < 8; j++) {
            int bit = (val >> (7 - j)) & 1;
            qrCode[i + 1][QR_SIZE - 8 + j] = bit ? BLACK : WHITE; // Encode data in the last rows
        }
    }
}

// Function to print the QR Code to the console
void printQRCode() {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            if (qrCode[i][j] == BLACK) {
                printf("##");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Function to save the QR code as a PPM image file
void saveQRCodeAsPPM(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file");
        return;
    }

    fprintf(file, "P3\n%d %d\n255\n", QR_SIZE * 10, QR_SIZE * 10);

    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            int color = qrCode[i][j] == BLACK ? 0 : 255;
            for (int x = 0; x < 10; x++) {
                for (int y = 0; y < 10; y++) {
                    fprintf(file, "%d %d %d ", color, color, color);
                }
            }
        }
    }
    fclose(file);
}

// Main function
int main() {
    char data[256];

    printf("Enter data to encode in QR Code: ");
    fgets(data, sizeof(data), stdin);
    data[strcspn(data, "\n")] = 0; // Remove newline character

    initializeQRCode();
    drawFinderPatterns();
    encodeData(data);
    
    printf("\nGenerated QR Code:\n");
    printQRCode();

    saveQRCodeAsPPM("qrcode.ppm");
    printf("\nQR Code saved as 'qrcode.ppm'\n");

    return 0;
}