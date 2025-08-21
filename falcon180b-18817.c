//Falcon-180B DATASET v1.0 Category: QR code reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODEWORDS 1000
#define MAX_VALUE 255

typedef struct {
    int x, y;
    int size;
    char value[MAX_VALUE];
} QRCode;

QRCode createQRCode(int size) {
    QRCode qrcode = {0};
    qrcode.size = size;
    return qrcode;
}

void addModule(QRCode *qrcode, int x, int y, char value) {
    if (x >= 0 && x < qrcode->size && y >= 0 && y < qrcode->size) {
        qrcode->value[y * qrcode->size + x] = value;
    }
}

void printQRCode(QRCode qrcode) {
    for (int y = 0; y < qrcode.size; y++) {
        for (int x = 0; x < qrcode.size; x++) {
            char c = qrcode.value[y * qrcode.size + x];
            if (c == '1') {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main() {
    char input[MAX_VALUE];
    printf("Enter QR code: ");
    fgets(input, MAX_VALUE, stdin);

    int size = strlen(input);
    QRCode qrcode = createQRCode(size);

    for (int i = 0; i < size; i++) {
        if (isdigit(input[i])) {
            addModule(&qrcode, i % size, size - 1 - i / size, input[i] - '0');
        } else if (input[i] == '1') {
            addModule(&qrcode, i % size, size - 1 - i / size, '1');
        }
    }

    printQRCode(qrcode);

    return 0;
}