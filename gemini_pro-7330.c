//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define QR_VERSION 10
#define QR_SIZE 25
#define QR_DATA_SIZE 64

unsigned char qr_code[QR_SIZE][QR_SIZE];

void set_qr_code_bit(int x, int y, int bit) {
    qr_code[y][x] = (qr_code[y][x] & 0x7F) | ((bit & 0x01) << 7);
}

int get_qr_code_bit(int x, int y) {
    return (qr_code[y][x] >> 7) & 0x01;
}

void print_qr_code() {
    for (int y = 0; y < QR_SIZE; y++) {
        for (int x = 0; x < QR_SIZE; x++) {
            printf("%c", get_qr_code_bit(x, y) ? '#' : '.');
        }
        printf("\n");
    }
}

void generate_qr_code(const char *data) {
    // Initialize QR code to all white bits
    memset(qr_code, 0, sizeof(qr_code));

    // Set finder patterns
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            set_qr_code_bit(i, j, 0x11);
            set_qr_code_bit(7 - i, j, 0x11);
            set_qr_code_bit(i, 7 - j, 0x11);
        }
    }

    // Set timing patterns
    for (int i = 0; i < 8; i++) {
        set_qr_code_bit(i, 6, 0x00);
        set_qr_code_bit(6, i, 0x00);
    }

    // Set alignment patterns
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            set_qr_code_bit(i + QR_SIZE / 2 - 2, j + QR_SIZE / 2 - 2, 0x11);
        }
    }

    // Set version information
    for (int i = 0; i < 6; i++) {
        set_qr_code_bit(7, i, 0x00);
        set_qr_code_bit(i, 7, 0x00);
    }

    // Set data bits
    int data_bit_index = 0;
    for (int y = QR_SIZE - 1; y >= 0; y--) {
        for (int x = QR_SIZE - 1; x >= 0; x--) {
            if (get_qr_code_bit(x, y)) {
                continue;
            }

            if (data_bit_index < strlen(data)) {
                set_qr_code_bit(x, y, data[data_bit_index++] & 0x01);
            } else {
                set_qr_code_bit(x, y, 0x11);
            }
        }
    }

    // Set error correction bits
    // TODO: Implement error correction

    // Print QR code
    print_qr_code();
}

int main() {
    char data[] = "Hello, world!";

    generate_qr_code(data);

    return 0;
}