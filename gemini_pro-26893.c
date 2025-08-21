//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    uint8_t *data;
    int width;
    int height;
} QRCode;

QRCode *qrcode_create(const char *text) {
    int text_length = strlen(text);
    int data_length = text_length + 1;
    uint8_t *data = malloc(data_length);
    memcpy(data, text, text_length);
    data[text_length] = '\0';

    int width = sqrt(data_length * 8);
    int height = width;
    uint8_t *qr_data = malloc(width * height);
    memset(qr_data, 0, width * height);

    int x = 0;
    int y = 0;
    int direction = 1;
    for (int i = 0; i < data_length * 8; i++) {
        int bit = (data[i / 8] >> (i % 8)) & 1;
        qr_data[y * width + x] = bit;

        if (x == width - 1 && y == height - 1) {
            break;
        }

        if (x == width - 1) {
            y++;
        } else if (y == 0) {
            x++;
        } else if (qr_data[(y - 1) * width + x] && qr_data[(y - 1) * width + x + 1]) {
            x++;
        } else if (qr_data[y * width + x + 1] && qr_data[(y + 1) * width + x + 1]) {
            y++;
        } else if (direction == 1) {
            x--;
        } else if (direction == 2) {
            y--;
        } else if (direction == 3) {
            x++;
        } else if (direction == 4) {
            y++;
        }

        if (x == 0 && y == 0) {
            direction = 2;
        } else if (x == width - 1 && y == height - 1) {
            direction = 4;
        } else if (x == 0 && y == height - 1) {
            direction = 1;
        } else if (x == width - 1 && y == 0) {
            direction = 3;
        }
    }

    QRCode *qrcode = malloc(sizeof(QRCode));
    qrcode->data = qr_data;
    qrcode->width = width;
    qrcode->height = height;
    return qrcode;
}

void qrcode_free(QRCode *qrcode) {
    free(qrcode->data);
    free(qrcode);
}

void qrcode_print(QRCode *qrcode) {
    for (int y = 0; y < qrcode->height; y++) {
        for (int x = 0; x < qrcode->width; x++) {
            printf("%c", qrcode->data[y * qrcode->width + x] ? '█' : ' ');
        }
        printf("\n");
    }
}

int main() {
    const char *text = "Hello, world!";
    QRCode *qrcode = qrcode_create(text);
    qrcode_print(qrcode);
    qrcode_free(qrcode);
    return 0;
}