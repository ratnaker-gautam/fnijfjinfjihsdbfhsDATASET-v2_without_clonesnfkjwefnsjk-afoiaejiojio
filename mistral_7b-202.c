//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void convert_hex_to_bin(char *hex, char *bin, int length) {
    int i, j;
    char hex_digit;
    unsigned int decimal;

    memset(bin, 0, length * 4); // Initialize binary array with zeros

    for (i = 0; i < length; i++) {
        hex_digit = hex[i];

        // Convert hex digit to decimal and then to binary
        if (isdigit(hex_digit)) {
            decimal = hex_digit - '0';
        } else {
            decimal = hex_digit - 'A' + 10; // A to F mapping
        }

        for (j = 0; j < 4; j++) { // Four bits in a nibble
            bin[i * 4 + j] = (decimal >> (4 - j)) & 0x01;
        }
    }
}

void convert_bin_to_hex(char *bin, char *hex, int length) {
    int i, j, nibble;

    for (i = 0; i < length; i += 4) {
        nibble = 0;

        for (j = 0; j < 4; j++) { // Four bits in a nibble
            nibble = nibble << 1 | bin[i + j];
        }

        // Convert binary nibble to hex digit
        if (nibble < 10) {
            hex[i / 4] = '0' + nibble;
        } else {
            hex[i / 4] = 'A' + (nibble - 10);
        }
    }
}

int main() {
    char hex[MAX_LENGTH + 1] = {0};
    char bin[MAX_LENGTH * 4 + 1] = {0};
    int length = 0;

    printf("Enter hexadecimal number (up to %d characters): ", MAX_LENGTH);
    fgets(hex, sizeof(hex), stdin);
    length = strlen(hex); // Remove newline character
    if (length > MAX_LENGTH) {
        printf("Error: Hexadecimal number too long.\n");
        return 1;
    }

    // Remove leading zeroes from hexadecimal number
    while (hex[0] == '0' && length > 1) {
        memmove(hex, hex + 1, length--);
    }

    // Convert hexadecimal to binary
    convert_hex_to_bin(hex, bin, length / 2);

    // Print binary representation
    printf("\nBinary representation of %s:\n", hex);
    printf("%s\n", bin);

    // Convert binary to hexadecimal
    char hex_result[MAX_LENGTH + 1] = {0};
    convert_bin_to_hex(bin, hex_result, length * 4);

    // Print hexadecimal representation
    printf("\nHexadecimal representation of binary %s:\n", bin);
    printf("%s\n", hex_result);

    return 0;
}