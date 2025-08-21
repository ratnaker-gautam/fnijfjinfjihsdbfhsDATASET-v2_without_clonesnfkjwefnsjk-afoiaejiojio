//MISTRAL-7B DATASET v1.0 Category: QR code generator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SQUARE_SIZE 21

void print_square(int value) {
    for (int i = 0; i < SQUARE_SIZE; i++) {
        for (int j = 0; j < SQUARE_SIZE; j++)
            printf("%c", value + (value ^ (i & j)) > 127 ? ' ' : '█');
        printf("\n");
    }
}

void generate_qr_code(char data[], int *code_matrix) {
    int size = 4;
    int data_len = strlen(data);
    int total_code_size = (data_len + 2) * size + size * size;

    memset(code_matrix, 0, total_code_size * sizeof(int));

    int i = 0;
    for (; i < data_len; i++) {
        int bit = data[i] & 0x01;
        for (int j = 0; j < size; j++)
            for (int k = 0; k < size; k++)
                code_matrix[i * size * size + j * size + k] = bit;
    }

    int first_data_bit_position = 0;
    for (int j = 0; j < size; j++)
        for (int k = 0; k < size; k++)
            code_matrix[first_data_bit_position++] = code_matrix[j * size * size + k * size + k];

    int version = (data_len + 1) >> 3;
    int version_code = version << 3;

    for (int bit = 0; bit < version_code; bit++)
        code_matrix[first_data_bit_position++] = 1;

    for (int i = 0; i < data_len; i++) {
        int bit = data[i] & 0x01;
        for (int pos = (i + 1) * size; pos < total_code_size; pos += size) {
            if (bit)
                for (int j = 0; j < size; j++)
                    code_matrix[pos + j] = code_matrix[pos + j] ^ 1;
        }
    }

    int data_start = 0;
    int data_end = version * size * size - 1;
    for (int i = 0; i < size * size; i++) {
        if (i >= data_start && i <= data_end)
            continue;

        int sum = 0;
        for (int j = 0; j < size; j++)
            for (int k = 0; k < size; k++)
                sum += code_matrix[i * size * size + j * size + k];

        if (sum % 2 == 0)
            code_matrix[i] = '█' - code_matrix[i];
    }
}

int main() {
    char data[] = "Hello, World!";
    int code_matrix[SQUARE_SIZE * SQUARE_SIZE];

    generate_qr_code(data, code_matrix);
    print_square(0);
    for (int i = 0; i < SQUARE_SIZE * SQUARE_SIZE; i++) {
        if (i % SQUARE_SIZE == 0)
            printf("\n");
        printf("%c", code_matrix[i]);
    }
    print_square(1);

    return 0;
}