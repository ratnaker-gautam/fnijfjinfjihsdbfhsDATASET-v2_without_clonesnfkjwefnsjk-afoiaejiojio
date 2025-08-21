//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QR_MAX_SIZE 100
#define QR_MAX_DATA 4296

typedef struct {
    int size;
    int data[QR_MAX_DATA];
} QRCode;

void initQRCode(QRCode *qrcode) {
    memset(qrcode->data, 0, sizeof(qrcode->data));
}

int getQRData(QRCode *qrcode, int x, int y) {
    return qrcode->data[y * qrcode->size + x];
}

void setQRData(QRCode *qrcode, int x, int y, int data) {
    qrcode->data[y * qrcode->size + x] = data;
}

int countQRData(QRCode *qrcode, int data) {
    int count = 0;

    for (int i = 0; i < qrcode->size; i++) {
        for (int j = 0; j < qrcode->size; j++) {
            if (getQRData(qrcode, i, j) == data) {
                count++;
            }
        }
    }

    return count;
}

void printQRCode(QRCode *qrcode) {
    for (int i = 0; i < qrcode->size; i++) {
        for (int j = 0; j < qrcode->size; j++) {
            printf("%d ", getQRData(qrcode, i, j));
        }
        printf("\n");
    }
}

void generateQRCode(char *data, int size) {
    QRCode qrcode;
    initQRCode(&qrcode);
    qrcode.size = size;

    int pos = 0;
    for (int i = 0; i < qrcode.size; i++) {
        for (int j = 0; j < qrcode.size; j++) {
            if (pos < strlen(data)) {
                setQRData(&qrcode, i, j, data[pos]);
            } else {
                setQRData(&qrcode, i, j, 0);
            }
            pos++;
        }
    }

    printf("QR Code:\n");
    printQRCode(&qrcode);
}

int main() {
    char *data = "Hello, World!";
    int size = 10;

    generateQRCode(data, size);

    return 0;
}