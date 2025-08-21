//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define QR_SIZE 21
#define QR_MAX_DATA (QR_SIZE * QR_SIZE - 1)

typedef struct {
    int x, y;
} Point;

typedef struct {
    int **data;
    int size;
} QRCode;

void init_qrcode(QRCode *qrcode) {
    int i, j;
    qrcode->size = QR_SIZE;
    qrcode->data = (int **)malloc(qrcode->size * sizeof(int *));
    for (i = 0; i < qrcode->size; i++) {
        qrcode->data[i] = (int *)malloc(qrcode->size * sizeof(int));
        for (j = 0; j < qrcode->size; j++) {
            qrcode->data[i][j] = 0;
        }
    }
}

void free_qrcode(QRCode *qrcode) {
    int i, j;
    for (i = 0; i < qrcode->size; i++) {
        free(qrcode->data[i]);
    }
    free(qrcode->data);
}

void set_qrcode_data(QRCode *qrcode, int *data, int len) {
    int i, j, k;
    for (i = 0; i < len; i++) {
        if (data[i] == 0) {
            qrcode->data[i/QR_SIZE][i%QR_SIZE] = 0;
        } else {
            qrcode->data[i/QR_SIZE][i%QR_SIZE] = 1;
        }
    }
}

void print_qrcode(QRCode *qrcode) {
    int i, j;
    for (i = 0; i < qrcode->size; i++) {
        for (j = 0; j < qrcode->size; j++) {
            printf("%d ", qrcode->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int len;
    char *data = "Hello, World! ";
    len = strlen(data);
    QRCode qrcode;
    init_qrcode(&qrcode);
    set_qrcode_data(&qrcode, (int *)data, len);
    print_qrcode(&qrcode);
    free_qrcode(&qrcode);
    return 0;
}