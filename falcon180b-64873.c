//Falcon-180B DATASET v1.0 Category: QR code reader ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000
#define MAX_DATA 1000

typedef struct {
    int size;
    int data[MAX_DATA];
} QRCode;

void initQRCode(QRCode* qr) {
    qr->size = 0;
    for (int i = 0; i < MAX_DATA; i++) {
        qr->data[i] = 0;
    }
}

void addData(QRCode* qr, int data) {
    if (qr->size >= MAX_DATA) {
        printf("Error: QR Code is full!\n");
        exit(1);
    }
    qr->data[qr->size++] = data;
}

void printQRCode(QRCode* qr) {
    for (int i = 0; i < qr->size; i++) {
        printf("%d ", qr->data[i]);
    }
    printf("\n");
}

int main() {
    char input[MAX_SIZE];
    QRCode qr;
    initQRCode(&qr);

    printf("Enter data to be encoded in QR Code:\n");
    fgets(input, MAX_SIZE, stdin);

    for (int i = 0; i < strlen(input); i++) {
        if (isdigit(input[i])) {
            addData(&qr, input[i] - '0');
        } else {
            printf("Error: Invalid input!\n");
            exit(1);
        }
    }

    printf("QR Code: ");
    printQRCode(&qr);

    return 0;
}