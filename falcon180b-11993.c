//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define QR_MAX_SIZE 100
#define QR_MAX_DATA 4200

typedef struct {
    int size;
    int data_size;
    int *data;
    char *filename;
} QRcode;

void qr_init(QRcode *qrcode, int size, int data_size, int *data) {
    qrcode->size = size;
    qrcode->data_size = data_size;
    qrcode->data = data;
    qrcode->filename = NULL;
}

void qr_set_filename(QRcode *qrcode, char *filename) {
    qrcode->filename = filename;
}

void qr_generate(QRcode *qrcode) {
    int i, j, k, x, y, count;
    int mask = 0x80;
    char *qr_data = (char *)malloc(qrcode->data_size + 1);
    memcpy(qr_data, qrcode->data, qrcode->data_size);

    for (i = 0; i < qrcode->size; i++) {
        for (j = 0; j < qrcode->size; j++) {
            count = 0;
            for (k = 0; k < 8; k++) {
                x = i * 8 + k;
                y = j * 8 + k;
                if ((qr_data[y / 8] >> (7 - k)) & 1) {
                    count++;
                }
            }
            if (count % 2 == 0) {
                qrcode->data[i * qrcode->size + j] = 0;
            } else {
                qrcode->data[i * qrcode->size + j] = 1;
            }
        }
    }

    if (qrcode->filename!= NULL) {
        FILE *fp = fopen(qrcode->filename, "wb");
        fwrite(qrcode->data, qrcode->data_size, 1, fp);
        fclose(fp);
    }

    free(qr_data);
}

void qr_free(QRcode *qrcode) {
    free(qrcode->data);
    free(qrcode->filename);
    memset(qrcode, 0, sizeof(QRcode));
}

int main() {
    QRcode qrcode;
    qr_init(&qrcode, 21, strlen("https://example.com"), (int *)"https://example.com");
    qr_set_filename(&qrcode, "example.png");
    qr_generate(&qrcode);
    qr_free(&qrcode);
    return 0;
}