//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIGITS 16
#define BINARY_BASE 2

void binary_to_decimal(int binary[], int size) {
    if (size == 0) {
        printf("%d\n", 0);
        return;
    }

    int rem = binary[size - 1] % BINARY_BASE;
    int quot = binary[size - 1] / BINARY_BASE;

    printf("%d", rem);

    binary_to_decimal(binary, size - 1);
}

void decimal_to_binary(int decimal[], int size) {
    if (size == 0) {
        printf("%d\n", 0);
        return;
    }

    int rem = decimal[size - 1] % 2;
    int quot = decimal[size - 1] / 2;

    binary_to_decimal(decimal, size - 1);

    printf("%d", rem);
}

int main() {
    int binary[] = {1, 1, 1, 1, 0, 1, 0, 1};
    int size = sizeof(binary) / sizeof(binary[0]);

    printf("Binary: ");
    binary_to_decimal(binary, size);

    printf("\n");

    int decimal[] = {1, 2, 4, 8, 16, 32, 64, 128};
    size = sizeof(decimal) / sizeof(decimal[0]);

    printf("Decimal: ");
    decimal_to_binary(decimal, size);

    printf("\n");

    return 0;
}