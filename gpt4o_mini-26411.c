//GPT-4o-mini DATASET v1.0 Category: QR code generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>

#define QR_VERSION   1
#define QR_SIZE      21
#define QR_MAX_DATA  25

typedef enum { false, true } bool;

typedef struct {
    uint8_t matrix[QR_SIZE][QR_SIZE];
    char data[QR_MAX_DATA];
} QRCode;

void initQRCode(QRCode *qr) {
    memset(qr->matrix, 0, sizeof(qr->matrix));
    memset(qr->data, 0, sizeof(qr->data));
}

void drawFinderPatterns(QRCode *qr) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if ((i == 0 || i == 6 || j == 0 || j == 6) || 
                (i >= 2 && i <= 4 && j >= 2 && j <= 4)) {
                qr->matrix[i][j] = 1;
                qr->matrix[i][QR_SIZE-j-1] = 1;
                qr->matrix[QR_SIZE-i-1][j] = 1;
            }
        }
    }
}

void addDataToQRCode(QRCode *qr, const char *input) {
    strncpy(qr->data, input, QR_MAX_DATA-1);
}

void encodeQRCode(QRCode *qr) {
    // Very simplistic encoding for demonstration. 
    // In a real implementation, this should adhere to the QR encoding standard.
    for (int i = 0; i < strlen(qr->data); i++) {
        for (int j = 0; j < 8 && (i * 8 + j) < QR_SIZE * QR_SIZE; j++) {
            if (qr->data[i] & (1 << (7 - j))) {
                qr->matrix[(i * 8 + j) / QR_SIZE][(i * 8 + j) % QR_SIZE] = 1;
            }
        }
    }
}

void printQRCode(const QRCode *qr) {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            printf(qr->matrix[i][j] ? "██" : "  ");
        }
        printf("\n");
    }
}

int main() {
    QRCode qr;
    initQRCode(&qr);

    printf("Enter the data to encode in QR Code (max 24 characters): ");
    fgets(qr.data, QR_MAX_DATA, stdin);
    qr.data[strcspn(qr.data, "\n")] = 0;  // Remove newline if present

    if (strlen(qr.data) > QR_MAX_DATA - 1) {
        fprintf(stderr, "Error: Input data exceeds maximum length.\n");
        return 1;
    }

    drawFinderPatterns(&qr);
    addDataToQRCode(&qr, qr.data);
    encodeQRCode(&qr);

    printf("\nGenerated QR Code:\n");
    printQRCode(&qr);

    return 0;
}