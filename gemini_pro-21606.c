//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <complex.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>

#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define abs(a) ((a) < 0 ? -(a) : (a))

#define QR_VERSION 1
#define QR_SIZE 21

typedef struct {
    uint8_t data;
    uint8_t mask;
} QRBit;

QRBit qr[QR_SIZE][QR_SIZE];

void initQR() {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            qr[i][j].data = 0;
            qr[i][j].mask = 0;
        }
    }
}

void setQRBit(int x, int y, uint8_t data, uint8_t mask) {
    qr[x][y].data = data;
    qr[x][y].mask = mask;
}

void printQR() {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            printf("%d ", qr[i][j].data);
        }
        printf("\n");
    }
}

int main() {
    initQR();

    // Set the finder patterns
    for (int i = 0; i < 7; i++) {
        setQRBit(i, 0, 1, 0);
        setQRBit(0, i, 1, 0);
        setQRBit(QR_SIZE - 1 - i, 0, 1, 0);
        setQRBit(0, QR_SIZE - 1 - i, 1, 0);
    }

    // Set the alignment patterns
    for (int i = 6; i <= QR_SIZE - 7; i += 7) {
        for (int j = 6; j <= QR_SIZE - 7; j += 7) {
            setQRBit(i, j, 1, 0);
            setQRBit(j, i, 1, 0);
        }
    }

    // Set the timing patterns
    for (int i = 6; i < QR_SIZE; i++) {
        setQRBit(i, 6, 1, 0);
        setQRBit(6, i, 1, 0);
    }

    // Set the version information
    for (int i = 0; i < 6; i++) {
        setQRBit(QR_SIZE - 11 + i, QR_SIZE - 9, QR_VERSION >> i & 1, 0);
        setQRBit(QR_SIZE - 9, QR_SIZE - 11 + i, QR_VERSION >> i & 1, 0);
    }

    // Set the data
    int data = 0;
    for (int i = QR_SIZE - 1; i >= 0; i--) {
        for (int j = QR_SIZE - 1; j >= 0; j--) {
            if ((i + j) % 2 == 0) {
                setQRBit(i, j, data >> 7, 0);
                data <<= 1;
            }
        }
    }

    // Set the format information
    int format = 0;
    for (int i = 0; i < 8; i++) {
        setQRBit(QR_SIZE - 1 - i, 8, format >> i & 1, 0);
        setQRBit(8, QR_SIZE - 1 - i, format >> i & 1, 0);
    }

    // Set the mask
    int mask = 0;
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                setQRBit(i, j, qr[i][j].data ^ mask, 1);
            }
        }
    }

    // Print the QR code
    printQR();

    return 0;
}