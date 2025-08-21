//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: protected
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_LEN 1024
#define MAX_OUTPUT_LEN 1024

// Structure to hold the binary data
typedef struct {
    uint8_t data[64];
    size_t len;
} binary_t;

// Function to convert binary to decimal
size_t binary_to_decimal(binary_t *bin) {
    size_t i, sum = 0;
    for (i = 0; i < bin->len; i++) {
        sum += pow(bin->data[i], 2);
    }
    return sum;
}

// Function to convert decimal to binary
binary_t *decimal_to_binary(size_t dec) {
    binary_t *bin = malloc(sizeof(binary_t));
    size_t i, j = 0;

    // Find the largest power of 2 less than or equal to dec
    for (i = 0; i < 64; i++) {
        if (dec < pow(2, i)) {
            break;
        }
    }

    // Initialize the binary array with leading 0s
    for (; i > 0; i--) {
        bin->data[j++] = 0;
    }

    // Append the remaining digits of dec to the binary array
    while (dec >= pow(2, i)) {
        bin->data[j++] = 1;
        dec -= pow(2, i);
    }

    // Set the length of the binary array
    bin->len = j;

    return bin;
}

int main() {
    // Test cases
    binary_t bin_10 = {
        .data = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80},
        .len = 8
    };
    binary_t bin_5 = {
        .data = {0x05},
        .len = 1
    };

    // Convert binary to decimal
    size_t dec_10 = binary_to_decimal(&bin_10);
    printf("Decimal value of binary %s: %zu\n", bin_10.data, dec_10);

    // Convert decimal to binary
    binary_t *bin_dec_10 = decimal_to_binary(dec_10);
    printf("Binary value of decimal %zu: %s\n", dec_10, bin_dec_10->data);

    // Convert binary to decimal
    size_t dec_5 = binary_to_decimal(&bin_5);
    printf("Decimal value of binary %s: %zu\n", bin_5.data, dec_5);

    // Convert decimal to binary
    binary_t *bin_dec_5 = decimal_to_binary(dec_5);
    printf("Binary value of decimal %zu: %s\n", dec_5, bin_dec_5->data);

    return 0;
}