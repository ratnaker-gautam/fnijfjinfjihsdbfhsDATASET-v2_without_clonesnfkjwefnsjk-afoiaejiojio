//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_VALUE 1000

void generate_qrcode(int value) {
    int qrcode[HEIGHT][WIDTH];

    // Initialize QR code with all 1s
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            qrcode[i][j] = 1;
        }
    }

    // Add data to QR code
    int data_bits = value % MAX_VALUE;
    int data_position = 0;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (qrcode[i][j] == 1 && data_bits == 1) {
                qrcode[i][j] = 0;
            } else if (qrcode[i][j] == 0 && data_bits == 0) {
                qrcode[i][j] = 1;
            }

            data_position++;

            if (data_position == MAX_VALUE) {
                data_position = 0;
            }
        }
    }

    // Print QR code
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (qrcode[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int value = rand() % MAX_VALUE;
    printf("Value: %d\n", value);

    generate_qrcode(value);

    return 0;
}