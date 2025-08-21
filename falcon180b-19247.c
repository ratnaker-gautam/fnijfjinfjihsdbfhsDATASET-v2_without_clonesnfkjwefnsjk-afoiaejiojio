//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define QRCODE_SIZE 10
#define MARGIN_SIZE 2

void drawQRCode(int qrCode[QRCODE_SIZE][QRCODE_SIZE], int x, int y) {
    for (int i = 0; i < QRCODE_SIZE; i++) {
        for (int j = 0; j < QRCODE_SIZE; j++) {
            if (qrCode[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

void generateQRCode(int qrCode[QRCODE_SIZE][QRCODE_SIZE], char* data) {
    int len = strlen(data);
    int pos = 0;
    int i = 0, j = 0;
    int mask = 1;
    int value = 0;

    for (i = 0; i < QRCODE_SIZE; i++) {
        for (j = 0; j < QRCODE_SIZE; j++) {
            value = 0;
            for (int k = 0; k < 8; k++) {
                if ((i*8+k) < len && (j*8+k) < len) {
                    value += ((int)data[i*8+k]) - 48;
                } else {
                    value += 0;
                }
            }
            qrCode[i][j] = value;
        }
    }
}

void addMargin(int qrCode[QRCODE_SIZE][QRCODE_SIZE]) {
    for (int i = 0; i < QRCODE_SIZE; i++) {
        qrCode[i][0] = 1;
        qrCode[i][QRCODE_SIZE-1] = 1;
    }
    for (int j = 0; j < QRCODE_SIZE; j++) {
        qrCode[0][j] = 1;
        qrCode[QRCODE_SIZE-1][j] = 1;
    }
}

int main() {
    int qrCode[QRCODE_SIZE][QRCODE_SIZE];
    char* data = "https://github.com/";
    generateQRCode(qrCode, data);
    addMargin(qrCode);
    drawQRCode(qrCode, 0, 0);

    return 0;
}