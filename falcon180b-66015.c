//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21
#define MAX_VALUE 255
#define MIN_VALUE 0

struct Pixel {
    int x, y;
    int value;
};

void generateQRCode(char* input) {
    int* data = malloc((strlen(input) * 8 + 1) * sizeof(int));
    int i, j, k, value, mask, bit;
    struct Pixel qrCode[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            qrCode[i][j].x = j;
            qrCode[i][j].y = i;
            qrCode[i][j].value = MIN_VALUE;
        }
    }

    for (i = 0; i < strlen(input); i++) {
        value = input[i] - '0';
        for (j = 0; j < 8; j++) {
            mask = 1 << (7 - j);
            bit = (value >> j) & 1;

            for (k = 0; k < 5; k++) {
                if (bit) {
                    qrCode[i*8+j][k*2].value = MAX_VALUE;
                } else {
                    qrCode[i*8+j][k*2].value = MIN_VALUE;
                }
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (qrCode[i][j].value == MAX_VALUE) {
                data[i*WIDTH+j] = MAX_VALUE;
            } else {
                data[i*WIDTH+j] = MIN_VALUE;
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (qrCode[i][j].value == MAX_VALUE) {
                printf("\033[1;31m");
            } else {
                printf("\033[1;30m");
            }
            printf("  ");
        }
        printf("\033[0m\n");
    }

    free(data);
}

int main() {
    srand(time(NULL));

    char* input = "Hello, World!";
    generateQRCode(input);

    return 0;
}