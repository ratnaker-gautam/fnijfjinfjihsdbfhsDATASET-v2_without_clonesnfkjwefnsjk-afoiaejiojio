//Falcon-180B DATASET v1.0 Category: QR code generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_VALUE 999

void draw_qrcode(int qrcode[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (qrcode[i][j] == 0) {
                printf("  ");
            } else {
                printf("##");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int qrcode[WIDTH][HEIGHT];
    int version = rand() % 10 + 1;
    int error_correction_level = rand() % 4;
    int mask = rand() % 8;

    int data_modules = (version - 1) * 4 + error_correction_level * 3 + (mask + 7) / 8;
    int total_modules = data_modules + 17;

    int pos_x = (WIDTH - total_modules) / 2;
    int pos_y = (HEIGHT - total_modules) / 2;

    int count = 0;
    int value = 1;

    qrcode[pos_y][pos_x] = 1;
    qrcode[pos_y][pos_x + 1] = 1;
    qrcode[pos_y + 1][pos_x] = 1;
    qrcode[pos_y + 1][pos_x + 1] = 1;

    int x = pos_x + 2;
    int y = pos_y + 2;
    while (count < data_modules) {
        if (value == 1) {
            qrcode[y][x] = 1;
        }
        value = (value + 1) % MAX_VALUE;
        if (value == 0) {
            value = 1;
        }
        x++;
        if (x == WIDTH - 2) {
            x = pos_x + 2;
            y++;
        }
        count++;
    }

    while (count < total_modules) {
        if (value == 1) {
            qrcode[y][x] = 1;
        }
        value = (value + 1) % MAX_VALUE;
        if (value == 0) {
            value = 1;
        }
        x++;
        if (x == WIDTH - 2) {
            x = pos_x + 2;
            y++;
        }
        count++;
    }

    draw_qrcode(qrcode);

    return 0;
}