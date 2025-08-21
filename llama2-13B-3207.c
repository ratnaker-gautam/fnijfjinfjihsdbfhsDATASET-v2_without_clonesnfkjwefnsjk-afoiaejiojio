//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: careful
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define BINARY_LENGTH 32
#define OCTAL_BASE 8
#define DECIMAL_BASE 10

void binary_to_octal(uint8_t binary[BINARY_LENGTH], uint8_t octal[BINARY_LENGTH]);
void binary_to_decimal(uint8_t binary[BINARY_LENGTH], uint8_t decimal[BINARY_LENGTH]);
void octal_to_binary(uint8_t octal[BINARY_LENGTH], uint8_t binary[BINARY_LENGTH]);
void decimal_to_binary(uint8_t decimal[BINARY_LENGTH], uint8_t binary[BINARY_LENGTH]);

int main() {
    uint8_t binary[BINARY_LENGTH] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80};
    uint8_t octal[BINARY_LENGTH] = {0};
    uint8_t decimal[BINARY_LENGTH] = {0};

    binary_to_octal(binary, octal);
    binary_to_decimal(binary, decimal);
    octal_to_binary(octal, binary);
    decimal_to_binary(decimal, binary);

    printf("Binary: %02x%02x%02x%02x%02x%02x%02x%02x\n",
           binary[0], binary[1], binary[2], binary[3], binary[4], binary[5], binary[6], binary[7]);
    printf("Octal: %o\n", octal[0]);
    printf("Decimal: %d\n", decimal[0]);

    return 0;
}

void binary_to_octal(uint8_t binary[BINARY_LENGTH], uint8_t octal[BINARY_LENGTH]) {
    int i, j;
    for (i = 0; i < BINARY_LENGTH; i++) {
        octal[i] = binary[i] / OCTAL_BASE;
        binary[i] %= OCTAL_BASE;
    }
}

void binary_to_decimal(uint8_t binary[BINARY_LENGTH], uint8_t decimal[BINARY_LENGTH]) {
    int i, j;
    for (i = 0; i < BINARY_LENGTH; i++) {
        decimal[i] = binary[i] * DECIMAL_BASE;
        binary[i] = binary[i] % DECIMAL_BASE;
    }
}

void octal_to_binary(uint8_t octal[BINARY_LENGTH], uint8_t binary[BINARY_LENGTH]) {
    int i, j;
    for (i = 0; i < BINARY_LENGTH; i++) {
        binary[i] = octal[i] * OCTAL_BASE;
        octal[i] = octal[i] % OCTAL_BASE;
    }
}

void decimal_to_binary(uint8_t decimal[BINARY_LENGTH], uint8_t binary[BINARY_LENGTH]) {
    int i, j;
    for (i = 0; i < BINARY_LENGTH; i++) {
        binary[i] = decimal[i] * DECIMAL_BASE;
        decimal[i] = decimal[i] % DECIMAL_BASE;
    }
}