//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define QR_VERSION 5
#define QR_SIZE (QR_VERSION * 4 + 17)

typedef unsigned char uchar;

bool qr_get_bit(uchar *data, int x, int y) {
    uchar bit = (data[x >> 3] >> (7 - (y & 7))) & 1;
    return bit;
}

void qr_set_bit(uchar *data, int x, int y, bool bit) {
    int bit_index = x >> 3;
    uchar mask = 1 << (7 - (y & 7));
    if (bit) {
        data[bit_index] |= mask;
    } else {
        data[bit_index] &= ~mask;
    }
}

void qr_make_codewords(uchar *data, const char *input) {
    int num_codewords = QR_VERSION * QR_VERSION * 4 + 17;
    uchar codewords[num_codewords];
    // ... (code generation logic) ...
}

void qr_make_matrix(uchar *data, uchar *codewords) {
    for (int y = 0; y < QR_SIZE; y++) {
        for (int x = 0; x < QR_SIZE; x++) {
            if (x == 6 && y >= 0 && y < 9) {
                qr_set_bit(data, x, y, true);
            } else if (y == 6 && x >= 0 && x < 9) {
                qr_set_bit(data, x, y, true);
            } else if (x > 6 && y > 6 && x + y == 12) {
                qr_set_bit(data, x, y, true);
            } else if (x > 6 && y < 6 && x - y == 1) {
                qr_set_bit(data, x, y, true);
            } else {
                qr_set_bit(data, x, y, qr_get_bit(codewords, x, y));
            }
        }
    }
}

void qr_print_matrix(uchar *data) {
    for (int y = 0; y < QR_SIZE; y++) {
        for (int x = 0; x < QR_SIZE; x++) {
            printf("%d ", qr_get_bit(data, x, y));
        }
        printf("\n");
    }
}

int main() {
    uchar data[QR_SIZE][QR_SIZE];
    char input[] = "Hello, world!";
    qr_make_codewords(data, input);
    qr_make_matrix(data, data);
    qr_print_matrix(data);
    return 0;
}