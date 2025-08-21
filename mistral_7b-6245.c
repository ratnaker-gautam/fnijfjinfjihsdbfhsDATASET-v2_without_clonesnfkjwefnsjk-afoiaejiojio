//MISTRAL-7B DATASET v1.0 Category: QR code generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define QR_SIZE 15
#define SYMBOL_SIZE (QR_SIZE / 3)
#define NUM_SYMBOLS 40

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    bool is_dark;
    point position;
} cell;

void create_qr_code(char *data, cell matrix[QR_SIZE][QR_SIZE]) {
    int code_length = strlen(data);
    int data_mask = 0x00FF;
    int ec_level = NUM_SYMBOLS - code_length;

    for (int i = 0; i < code_length; i++) {
        matrix[(i + 1) / 3 % QR_SIZE][(i + 1) / 3 * 3 / 2 + i / 3 % 2] = (cell){true, {i / 3, i % 3}};
        matrix[(i + 1) / 3 % QR_SIZE][(i + 1) / 3 * 3 / 2 + 1 - i / 3 % 2] = (cell){true, {i / 3, 1 + i % 3}};

        int data_bit = (data[i] >> (7 - i % 8)) & data_mask;

        if (data_bit == 0) {
            for (int j = 0; j < ec_level; j++) {
                int pos_x = (i + j) % QR_SIZE;
                int pos_y = i / 3 * 3 + j / 3;
                matrix[pos_x][pos_y] = (cell){false, {pos_x, pos_y}};
            }
        }
    }
}

void print_matrix(cell matrix[QR_SIZE][QR_SIZE]) {
    for (int i = 0; i < QR_SIZE; i++) {
        for (int j = 0; j < QR_SIZE; j++) {
            printf("%s", matrix[i][j].is_dark ? "#" : ".");
        }
        printf("\n");
    }
}

int main() {
    char data[] = "HELLO";
    cell qr_code_matrix[QR_SIZE][QR_SIZE];

    create_qr_code(data, qr_code_matrix);
    print_matrix(qr_code_matrix);

    return 0;
}