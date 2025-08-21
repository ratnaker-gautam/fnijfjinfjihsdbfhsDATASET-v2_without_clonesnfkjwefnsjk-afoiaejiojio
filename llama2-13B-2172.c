//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: detailed
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BINARY_SIZE 16
#define MAX_INPUT_SIZE 1024

void binary_to_decimal(uint8_t binary[BINARY_SIZE], int decimal[BINARY_SIZE]);
void decimal_to_binary(int decimal[BINARY_SIZE], uint8_t binary[BINARY_SIZE]);

int main() {
    uint8_t binary[BINARY_SIZE];
    int decimal[BINARY_SIZE];

    // Convert binary to decimal
    binary_to_decimal(binary, decimal);

    // Print the decimal representation
    printf("Decimal representation: ");
    for (int i = 0; i < BINARY_SIZE; i++) {
        printf("%d", decimal[i]);
        if (i < BINARY_SIZE - 1) {
            printf(" x ");
        }
    }
    printf("\n");

    // Convert decimal to binary
    decimal_to_binary(decimal, binary);

    // Print the binary representation
    printf("Binary representation: ");
    for (int i = 0; i < BINARY_SIZE; i++) {
        printf("%d", binary[i]);
        if (i < BINARY_SIZE - 1) {
            printf(" ");
        }
    }
    printf("\n");

    return 0;
}

void binary_to_decimal(uint8_t binary[BINARY_SIZE], int decimal[BINARY_SIZE]) {
    int i, j;
    for (i = 0; i < BINARY_SIZE; i++) {
        decimal[i] = 0;
        for (j = 0; j < 4; j++) {
            if (binary[i * 4 + j] == 1) {
                decimal[i] += pow(2, j);
            }
        }
    }
}

void decimal_to_binary(int decimal[BINARY_SIZE], uint8_t binary[BINARY_SIZE]) {
    int i, j;
    for (i = 0; i < BINARY_SIZE; i++) {
        binary[i] = 0;
        for (j = 0; j < 4; j++) {
            if (decimal[i] & (1 << j)) {
                binary[i * 4 + j] = 1;
            }
        }
    }
}