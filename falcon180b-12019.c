//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define QR_MAX 1000 // maximum size of QR code
#define QR_SZ 21 // size of each QR code module
#define QR_BW 8 // number of pixels in each QR code module

typedef struct {
    int x, y;
} Point;

typedef struct {
    int x, y;
    int dx, dy;
} Vector;

typedef struct {
    int size;
    char data[QR_MAX];
} QRCode;

void init_qr(QRCode *qr) {
    qr->size = 0;
    memset(qr->data, 0, QR_MAX);
}

void destroy_qr(QRCode *qr) {
    free(qr->data);
}

int get_qr_size(QRCode *qr) {
    return qr->size;
}

char *get_qr_data(QRCode *qr) {
    return qr->data;
}

void set_qr_data(QRCode *qr, char *data) {
    strncpy(qr->data, data, QR_MAX);
    qr->size = strlen(qr->data);
}

void generate_qr(QRCode *qr) {
    int size = qr->size;
    int mask = 0x80;
    int pos = 0;
    int data = 0;

    for (int i = 0; i < size; i++) {
        data |= (qr->data[i] & mask) << pos;
        pos += 4;
        if (pos == 8) {
            int val = data & 0x7F;
            int type = (data >> 7) & 0x7;

            if (type == 1) {
                printf("Error: Invalid data\n");
                destroy_qr(qr);
                exit(1);
            }

            if (val == 0) {
                printf("Error: Invalid data\n");
                destroy_qr(qr);
                exit(1);
            }

            int x = (i % 3) * QR_BW;
            int y = (i / 3) * QR_BW;

            if (type == 0) {
                printf("Drawing module at (%d, %d)\n", x, y);
            } else {
                printf("Drawing separator at (%d, %d)\n", x, y);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    QRCode qr;
    init_qr(&qr);

    set_qr_data(&qr, "Hello, world!");
    generate_qr(&qr);

    destroy_qr(&qr);

    return 0;
}