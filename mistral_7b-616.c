//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 50

void print_hex(unsigned char hex) {
    if (hex > 9) {
        putchar('A' + (hex - 10));
    } else {
        putchar('0' + hex);
    }
}

void convert_hex_to_binary(unsigned char hex, int bit_count) {
    int i;
    unsigned char binary[9];
    memset(binary, '0', sizeof(binary));

    for (i = 0; i < bit_count; i++) {
        if (hex & (1 << (7 - i))) {
            binary[7 - i] = '1';
        }
    }

    for (i = 0; i < 8; i++) {
        putchar(binary[i]);
    }
    putchar('\n');
}

void hex_string_to_binary(char *hex_string) {
    int str_len = strlen(hex_string);
    unsigned char current_char, hex_value;
    int bit_count = 0;

    for (int i = 0; i < str_len; i += 2) {
        current_char = hex_string[i];

        if (isxdigit(current_char)) {
            if (isdigit(current_char)) {
                hex_value = current_char - '0';
            } else {
                hex_value = 10 + (current_char - 'A');
            }

            bit_count += 4;
            convert_hex_to_binary(hex_value, bit_count);
            bit_count += 4;
        }

        current_char = hex_string[i + 1];

        if (isxdigit(current_char)) {
            if (isdigit(current_char)) {
                hex_value = current_char - '0';
            } else {
                hex_value = 10 + (current_char - 'A');
            }

            bit_count += 4;
            convert_hex_to_binary(hex_value, bit_count);
            bit_count += 4;
        }
    }
}

int main() {
    char hex_string[MAX_INPUT_SIZE];

    printf("Enter a hexadecimal string: ");
    fgets(hex_string, MAX_INPUT_SIZE, stdin);

    hex_string[strcspn(hex_string, "\n")] = '\0'; // Remove newline character

    printf("Converting '%s' to binary:\n", hex_string);
    hex_string_to_binary(hex_string);

    return 0;
}