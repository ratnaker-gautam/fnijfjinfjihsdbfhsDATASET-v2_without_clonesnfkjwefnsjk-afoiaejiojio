//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define SIZE (WIDTH * HEIGHT)
#define BLACK 0
#define WHITE 1

int qr_generate(int data[], int size);
void print_qr(int qr[SIZE]);

int main() {
    int data[] = {0, 1, 0, 1, 0, 0, 0, 1, 1, 0};
    int qr[SIZE];

    if (qr_generate(data, 10)!= 0) {
        printf("Error generating QR code\n");
        return 1;
    }

    print_qr(qr);

    return 0;
}

int qr_generate(int data[], int size) {
    int qr[SIZE];
    int mask = 0x80;
    int i, j, k, bit;

    for (i = 0; i < size; i++) {
        data[i] &= 0x7f;
    }

    for (i = 0; i < size; i++) {
        if (data[i] == 0) {
            qr[i] = BLACK;
        } else {
            qr[i] = WHITE;
        }
    }

    for (i = 0; i < size; i++) {
        if (qr[i] == BLACK) {
            for (j = 0; j < size; j++) {
                if (qr[j] == WHITE) {
                    for (k = 0; k < size; k++) {
                        if (qr[k] == WHITE) {
                            bit = 1;
                            for (int l = 0; l < 8; l++) {
                                if (data[i + l] & mask) {
                                    bit = 0;
                                    break;
                                }
                            }
                            if (bit) {
                                qr[k] = BLACK;
                            }
                        }
                    }
                }
            }
        }
    }

    return 0;
}

void print_qr(int qr[SIZE]) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (qr[i * HEIGHT + j] == BLACK) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}