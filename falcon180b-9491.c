//Falcon-180B DATASET v1.0 Category: QR code reader ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_QR_CODE_SIZE 1000

struct QRCode {
    int size;
    char data[MAX_QR_CODE_SIZE];
};

void readQRCode(struct QRCode *qrcode) {
    // read QR code from input stream
    qrcode->size = 0;
    char c;
    while ((c = fgetc(stdin))!= EOF) {
        if (isprint(c)) {
            qrcode->data[qrcode->size++] = toupper(c);
        }
    }
    qrcode->data[qrcode->size] = '\0';
}

int isValidQRCode(struct QRCode *qrcode) {
    // check if QR code is valid
    int i, j, k;
    for (i = 0, j = qrcode->size - 1; i < j; i++, j--) {
        if (qrcode->data[i]!= qrcode->data[j]) {
            return 0;
        }
    }
    return 1;
}

void printQRCode(struct QRCode *qrcode) {
    // print QR code data
    printf("QR code data: %s\n", qrcode->data);
}

int main() {
    struct QRCode qrcode;
    readQRCode(&qrcode);
    if (isValidQRCode(&qrcode)) {
        printQRCode(&qrcode);
    } else {
        printf("Invalid QR code!\n");
    }
    return 0;
}