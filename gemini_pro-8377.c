//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct {
    int size;
    bool data[MAX_SIZE][MAX_SIZE];
} QRCode;

QRCode* createQRCode(int size) {
    QRCode* qrCode = malloc(sizeof(QRCode));
    qrCode->size = size;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            qrCode->data[i][j] = false;
        }
    }

    return qrCode;
}

void freeQRCode(QRCode* qrCode) {
    free(qrCode);
}

bool setBit(QRCode* qrCode, int x, int y, bool bit) {
    if (x < 0 || x >= qrCode->size || y < 0 || y >= qrCode->size) {
        return false;
    }

    qrCode->data[x][y] = bit;
    return true;
}

bool getBit(QRCode* qrCode, int x, int y) {
    if (x < 0 || x >= qrCode->size || y < 0 || y >= qrCode->size) {
        return false;
    }

    return qrCode->data[x][y];
}

void printQRCode(QRCode* qrCode) {
    for (int i = 0; i < qrCode->size; i++) {
        for (int j = 0; j < qrCode->size; j++) {
            printf("%c", qrCode->data[i][j] ? '■' : '□');
        }
        printf("\n");
    }
}

int main() {
    QRCode* qrCode = createQRCode(21);

    // Set the finder patterns
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            setBit(qrCode, i, j, true);
            setBit(qrCode, i, qrCode->size - 1 - j, true);
            setBit(qrCode, qrCode->size - 1 - i, j, true);
        }
    }

    // Set the timing patterns
    for (int i = 6; i < qrCode->size - 1; i++) {
        setBit(qrCode, i, 6, true);
        setBit(qrCode, 6, i, true);
    }

    // Set the alignment patterns
    for (int i = 18; i < qrCode->size - 2; i += 2) {
        setBit(qrCode, i, i, true);
        setBit(qrCode, i, qrCode->size - 1 - i, true);
        setBit(qrCode, qrCode->size - 1 - i, i, true);
    }

    // Set the version information
    int version = 1;
    for (int i = 0; i < 6; i++) {
        setBit(qrCode, qrCode->size - 11 + i, 0, (version >> i) & 1);
        setBit(qrCode, 0, qrCode->size - 11 + i, (version >> i) & 1);
    }

    // Set the data
    char* data = "Hello, world!";
    int dataLength = strlen(data);
    int dataIndex = 0;
    int x = qrCode->size - 1;
    int y = qrCode->size - 1;
    int direction = -1;

    while (dataIndex < dataLength) {
        if (direction == -1) {
            x--;
        } else if (direction == 1) {
            x++;
        }

        if (getBit(qrCode, x, y)) {
            y--;
            direction = -direction;
        } else {
            setBit(qrCode, x, y, true);
            qrCode->data[x][y] = data[dataIndex];
            dataIndex++;
            y++;
        }
    }

    // Print the QR code
    printQRCode(qrCode);

    // Free the QR code
    freeQRCode(qrCode);

    return 0;
}