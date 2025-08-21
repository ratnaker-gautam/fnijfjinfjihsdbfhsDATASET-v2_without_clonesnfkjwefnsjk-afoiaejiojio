//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QR_VERSION 1
#define QR_SIZE 21
#define BLACK 1
#define WHITE 0

typedef struct {
    int size;
    int data[QR_SIZE][QR_SIZE];
} QRCode;

void initializeQRCode(QRCode *qr) {
    qr->size = QR_SIZE;
    for (int i = 0; i < qr->size; i++) {
        for (int j = 0; j < qr->size; j++) {
            qr->data[i][j] = WHITE;
        }
    }
}

void setModule(QRCode *qr, int x, int y, int color) {
    if (x < 0 || x >= qr->size || y < 0 || y >= qr->size) {
        return; // Out of bounds
    }
    qr->data[y][x] = color;
}

void addFinderPatterns(QRCode *qr) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (i == 0 || i == 6 || j == 0 || j == 6 || (i >= 2 && i <= 4 && j >= 2 && j <= 4)) {
                setModule(qr, 0, 0, BLACK);
                setModule(qr, 0, QR_SIZE - 1, BLACK);
                setModule(qr, QR_SIZE - 1, 0, BLACK);
                setModule(qr, 0, j, BLACK);
                setModule(qr, 6, j, BLACK);
                setModule(qr, i, 0, BLACK);
                setModule(qr, i, 6, BLACK);
            }
        }
    }
}

void printQRCode(QRCode *qr) {
    for (int i = 0; i < qr->size; i++) {
        for (int j = 0; j < qr->size; j++) {
            if (qr->data[i][j] == BLACK) {
                printf("██");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void generateQRCode(const char *input) {
    QRCode qr;
    initializeQRCode(&qr);
    addFinderPatterns(&qr);
    
    // In a real implementation, you would encode the input into the QR code here
    
    printf("Generated QR Code for \"%s\":\n", input);
    printQRCode(&qr);
}

int main() {
    char input[256];
    printf("Enter text to generate QR Code: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;  // Remove newline

    if (strlen(input) > 0) {
        generateQRCode(input);
    } else {
        printf("No input provided.\n");
    }

    return 0;
}