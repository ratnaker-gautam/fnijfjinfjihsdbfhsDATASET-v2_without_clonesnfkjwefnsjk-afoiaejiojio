//Falcon-180B DATASET v1.0 Category: QR code reader ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    int row;
    int col;
    int size;
    int data[MAX_SIZE];
} QRCode;

QRCode* createQRCode(int size) {
    QRCode* qr = (QRCode*) malloc(sizeof(QRCode));
    qr->row = size + 2;
    qr->col = size + 2;
    qr->size = size;
    memset(qr->data, 0, MAX_SIZE);
    return qr;
}

void setQRCode(QRCode* qr, int row, int col, int value) {
    if (row >= 0 && col >= 0 && row < qr->row && col < qr->col) {
        int index = (row * qr->col) + col;
        qr->data[index] = value;
    }
}

void printQRCode(QRCode* qr) {
    for (int i = 0; i < qr->row; i++) {
        for (int j = 0; j < qr->col; j++) {
            printf("%d ", qr->data[(i * qr->col) + j]);
        }
        printf("\n");
    }
}

int main() {
    int size;
    printf("Enter QR code size: ");
    scanf("%d", &size);

    QRCode* qr = createQRCode(size);

    int choice;
    while (1) {
        printf("\n1. Set QR code\n2. Print QR code\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            int row, col, value;
            printf("Enter row: ");
            scanf("%d", &row);
            printf("Enter column: ");
            scanf("%d", &col);
            printf("Enter value: ");
            scanf("%d", &value);
            setQRCode(qr, row, col, value);
            break;
        case 2:
            printQRCode(qr);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}