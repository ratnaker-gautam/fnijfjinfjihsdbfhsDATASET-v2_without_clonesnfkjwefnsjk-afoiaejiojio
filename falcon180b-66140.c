//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    int x;
    int y;
} point_t;

typedef struct {
    char data[WIDTH * HEIGHT];
} qrcode_t;

void init_qrcode(qrcode_t *qrcode) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        qrcode->data[i] = 0;
    }
}

void draw_qrcode(qrcode_t *qrcode) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (qrcode->data[y * WIDTH + x] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generate_qrcode(qrcode_t *qrcode) {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 2 == 0) {
                qrcode->data[y * WIDTH + x] = 1;
            } else {
                qrcode->data[y * WIDTH + x] = 0;
            }
        }
    }
}

int main() {
    qrcode_t qrcode;
    init_qrcode(&qrcode);
    generate_qrcode(&qrcode);
    draw_qrcode(&qrcode);

    return 0;
}