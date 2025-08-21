//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_QR_SIZE 256

typedef struct QRCode {
    int size;
    char **data;
} QRCode;

QRCode *qrcode_init(int size) {
    QRCode *qr = malloc(sizeof(QRCode));
    qr->size = size;
    qr->data = malloc(size * size * sizeof(char));
    return qr;
}

void qrcode_encode(QRCode *qr, char *str) {
    int i, j, k, l, d, r, x, y;
    char **matrix = qr->data;

    l = strlen(str);
    k = l % 2 == 0 ? l / 2 : (l / 2) + 1;
    r = MAX_QR_SIZE - k;
    x = k;
    y = r;

    for (i = 0; i < k; i++) {
        for (j = 0; j < r; j++) {
            matrix[i][j] = 0;
        }
    }

    for (i = 0; str[i] != '\0'; i++) {
        switch (str[i]) {
            case 'A':
                matrix[x][y] = 1;
                x++;
                break;
            case 'B':
                matrix[x][y] = 2;
                x++;
                break;
            case 'C':
                matrix[x][y] = 3;
                x++;
                break;
            case 'D':
                matrix[x][y] = 4;
                x++;
                break;
            case 'E':
                matrix[x][y] = 5;
                x++;
                break;
            case 'F':
                matrix[x][y] = 6;
                x++;
                break;
            case 'G':
                matrix[x][y] = 7;
                x++;
                break;
            case 'H':
                matrix[x][y] = 8;
                x++;
                break;
            case 'I':
                matrix[x][y] = 9;
                x++;
                break;
            case 'J':
                matrix[x][y] = 10;
                x++;
                break;
            default:
                break;
        }
    }

    qrcode_print(qr);
}

void qrcode_print(QRCode *qr) {
    int i, j;
    char **matrix = qr->data;

    for (i = 0; i < qr->size; i++) {
        for (j = 0; j < qr->size; j++) {
            printf("%c ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    QRCode *qr = qrcode_init(25);
    qrcode_encode(qr, "HELLO WORLD!");
    return 0;
}