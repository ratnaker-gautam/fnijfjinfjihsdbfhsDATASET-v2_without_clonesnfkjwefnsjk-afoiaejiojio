//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define BLACK 'X'
#define WHITE 'O'

typedef struct {
    char **data;
    int size;
} QRCode;

QRCode *generateQRCode(char *input) {
    int i, j, k, n = strlen(input);
    QRCode *qr = malloc(sizeof(QRCode));
    qr->size = (n + 7) / 8;
    qr->data = malloc(sizeof(char *) * qr->size);
    for (i = 0; i < qr->size; i++) {
        qr->data[i] = malloc(sizeof(char) * qr->size);
        for (j = 0; j < qr->size; j++) {
            qr->data[i][j] = WHITE;
        }
    }
    for (i = 0; i < n; i++) {
        if (input[i] == 'X') {
            for (j = 0; j < qr->size; j++) {
                for (k = 0; k < qr->size; k++) {
                    if ((j - 3 + k / 2) / qr->size == i / 8 && (k % 2 == 0 && input[i] == '1' || k % 2 == 1 && input[i] == '0')) {
                        qr->data[j][k] = BLACK;
                    }
                }
            }
        }
    }
    return qr;
}

void printQRCode(QRCode *qr) {
    int i, j;
    for (i = 0; i < qr->size; i++) {
        for (j = 0; j < qr->size; j++) {
            printf("%c", qr->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char *input = "Romeo, Romeo! wherefore art thou Romeo?\nDeny thy father and refuse thy name;\nOr, if thou wilt not, be but sworn my love,\nAnd I'll no longer be a Capulet.\n";
    QRCode *qr = generateQRCode(input);
    printQRCode(qr);
    free(qr->data);
    free(qr);
    return 0;
}