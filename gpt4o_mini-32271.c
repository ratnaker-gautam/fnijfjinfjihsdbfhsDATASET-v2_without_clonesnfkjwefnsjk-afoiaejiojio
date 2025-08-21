//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VERSION 1
#define ALIGNMENT 7
#define MAX_SIZE 177
#define ERROR_CORRECTION 'L'

typedef struct {
    unsigned char matrix[MAX_SIZE][MAX_SIZE];
    int size;
} QRCode;

void initializeQRCode(QRCode* qr) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            qr->matrix[i][j] = 0;
        }
    }
    qr->size = 21; // Minimum QR Code version size
}

void drawFinderPatterns(QRCode* qr) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (i == 0 || i == 6 || j == 0 || j == 6 || (i >= 2 && i <= 4 && j >= 2 && j <= 4)) {
                qr->matrix[0 + i][0 + j] = 1; // Top-left
                qr->matrix[0 + i][ALIGNMENT + j] = 1; // Top-right
                qr->matrix[ALIGNMENT + i][0 + j] = 1; // Bottom-left
            }
        }
    }
}

void encodeData(QRCode* qr, const char* data) {
    // For simplicity, we will directly embed ASCII values into the QR matrix
    int index = 0;
    for (int i = 0; i < qr->size; i++) {
        for (int j = 0; j < qr->size; j++) {
            if (i > 6 || j > 6) {
                if (index < strlen(data)) {
                    qr->matrix[i][j] = (data[index] >> ((i + j) % 8)) & 1;
                    index++;
                } else {
                    qr->matrix[i][j] = 0; // Fill empty space with zeros
                }
            }
        }
    }
}

void displayQRCode(QRCode* qr) {
    printf("Post-Apocalyptic QR Code:\n");
    for (int i = 0; i < qr->size; i++) {
        for (int j = 0; j < qr->size; j++) {
            printf(qr->matrix[i][j] ? "██" : "  "); // Display QR code
        }
        printf("\n");
    }
}

void saveQRCodeToFile(QRCode* qr, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("Failed to open file for saving QR code");
        return;
    }
    fwrite(qr->matrix, sizeof(unsigned char), MAX_SIZE * MAX_SIZE, file);
    fclose(file);
    printf("QR Code saved to %s\n", filename);
}

int main() {
    char data[256];
    printf("Welcome, Survivor. \n");
    printf("Enter the secret message to encode (only 255 characters): ");
    fgets(data, sizeof(data), stdin);
    data[strcspn(data, "\n")] = '\0'; // Strip newline character

    QRCode qr;
    initializeQRCode(&qr);
    drawFinderPatterns(&qr);
    encodeData(&qr, data);
    displayQRCode(&qr);
    saveQRCodeToFile(&qr, "post_apocalyptic_qr.bin");

    printf("Take care, and may your secrets remain hidden! \n");
    return 0;
}