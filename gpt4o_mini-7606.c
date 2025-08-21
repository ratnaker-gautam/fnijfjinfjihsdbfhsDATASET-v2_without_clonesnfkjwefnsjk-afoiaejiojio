//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define QR_VERSION 1
#define QR_SIZE 21

typedef enum {
    BIT_TYPE_NUMERIC = 0,
    BIT_TYPE_ALPHANUMERIC,
    BIT_TYPE_BYTE,
    BIT_TYPE_KANJI,
} BitType;

typedef struct {
    unsigned char matrix[QR_SIZE][QR_SIZE];
    int size;
} QRMatrix;

void initMatrix(QRMatrix* qr) {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            qr->matrix[i][j] = 0;
        }
    }
    qr->size = QR_SIZE;
}

void drawFinderPatterns(QRMatrix* qr) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (i == 0 || i == 6 || j == 0 || j == 6 || (i >= 2 && i <= 4 && j >= 2 && j <= 4)) {
                qr->matrix[i][j] = 1;
                qr->matrix[0][QR_SIZE - 1 - j] = 1;
                qr->matrix[QR_SIZE - 1 - i][0] = 1;
            }
        }
    }
}

void drawTimingPatterns(QRMatrix* qr) {
    for (int i = 8; i < QR_SIZE - 8; i++) {
        qr->matrix[6][i] = (i % 2);
        qr->matrix[i][6] = (i % 2);
    }
}

void addDataToMatrix(QRMatrix* qr, const char* data) {
    // Simplistic addition of data example. 
    // This must be expanded to encode data properly for QR codes.
    int i = 0, j = QR_SIZE - 1;
    for (int k = 0; k < strlen(data); k++) {
        qr->matrix[i][j] = (data[k] % 2);
        j--;
        if (j < 0) {
            j = QR_SIZE - 1;
            i++;
            if (i >= QR_SIZE) break;
        }
    }
}

void printQRCode(const QRMatrix* qr) {
    printf("\nGenerated QR Code:\n");
    for (int i = 0; i < qr->size; i++) {
        for (int j = 0; j < qr->size; j++) {
            if (qr->matrix[i][j] == 1) {
                printf("##");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

char* getInputData() {
    char* inputData = malloc(256);
    if (!inputData) {
        perror("Unable to allocate memory for input data");
        exit(EXIT_FAILURE);
    }

    printf("Enter data to encode in QR Code: ");
    fgets(inputData, 256, stdin);
    inputData[strcspn(inputData, "\n")] = 0;  // Remove newline character
    return inputData;
}

int main() {
    QRMatrix qr;
    initMatrix(&qr);
    drawFinderPatterns(&qr);
    drawTimingPatterns(&qr);

    char* data = getInputData();
    addDataToMatrix(&qr, data);
    
    printQRCode(&qr);
    
    free(data);
    return 0;
}