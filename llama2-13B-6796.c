//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: complete
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BINARY_DIGITS 8
#define BINARY_STRING_SIZE 100

void binary_to_decimal(uint8_t binary[BINARY_DIGITS], int *decimal) {
    int i, j;
    uint8_t temp;
    *decimal = 0;

    for (i = 0; i < BINARY_DIGITS; i++) {
        temp = binary[i];
        for (j = 0; j < BINARY_DIGITS; j++) {
            if (temp & (1 << j)) {
                *decimal = *decimal * 2 + (j * 2);
            }
        }
    }
}

void decimal_to_binary(int decimal, uint8_t binary[BINARY_DIGITS]) {
    int i, j;
    uint8_t temp;

    for (i = 0; i < BINARY_DIGITS; i++) {
        temp = decimal % 2;
        decimal /= 2;
        binary[i] = temp;
    }
}

int main() {
    uint8_t binary[BINARY_DIGITS] = {0x11, 0x01, 0x10, 0x00, 0x11, 0x00, 0x10, 0x01};
    int decimal;

    binary_to_decimal(binary, &decimal);
    printf("Decimal: %d\n", decimal);

    decimal = 12;
    binary_to_decimal(binary, &decimal);
    printf("Binary: %s\n", binary);

    decimal = 123;
    decimal_to_binary(decimal, binary);
    printf("Binary: %s\n", binary);

    return 0;
}