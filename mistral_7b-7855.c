//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

void print_hex(unsigned char hex) {
    if (hex >= 0x10) {
        printf(" %X", hex - 0x10);
    } else {
        printf(" %02X", hex);
    }
}

void convert_hex_to_bin(unsigned char hex, unsigned char *bin, int size) {
    unsigned char bit;
    for (int i = size - 1; i >= 0; --i) {
        bit = (hex >> i) & 0x01;
        bin[i] = bit;
    }
}

int hex_to_decimal(unsigned char hex) {
    if (hex >= '0' && hex <= '9') {
        return hex - '0';
    } else if (hex >= 'A' && hex <= 'F') {
        return hex - 'A' + 10;
    }
    return -1;
}

int main(void) {
    unsigned char input[MAX_INPUT_SIZE];
    unsigned char bin[MAX_INPUT_SIZE];
    int size;

    printf("Enter the hexadecimal string: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    size = strlen(input);
    if (size > MAX_INPUT_SIZE) {
        printf("Error: Input string size exceeded the limit.\n");
        return 1;
    }

    for (int i = 0; i < size; ++i) {
        if (isxdigit(input[i]) == 0) {
            printf("Error: Invalid character found in the input string.\n");
            return 1;
        }
    }

    for (int i = 0; i < size; ++i) {
        input[i] = toupper(input[i]);
        unsigned char hex = hex_to_decimal(input[i]);
        convert_hex_to_bin(hex, bin, 8);
        for (int j = 0; j < 8; ++j) {
            print_hex(bin[j]);
        }
        printf(" ");
    }

    printf("\n");

    return 0;
}