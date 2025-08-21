//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HEX_TO_BINARY_SIZE 256
#define MAX_HEX_STRING_LENGTH 100
#define BINARY_TO_HEX_SIZE 32

typedef struct Hexadecimal {
    unsigned char hex[MAX_HEX_STRING_LENGTH / 2];
    unsigned char binary[HEX_TO_BINARY_SIZE];
} Hexadecimal;

Hexadecimal hex_to_binary(Hexadecimal hex_value) {
    memset(hex_value.binary, 0, HEX_TO_BINARY_SIZE);

    for (size_t i = 0; i < strlen(hex_value.hex) / 2; i++) {
        unsigned char byte = 0;
        sscanf(&hex_value.hex[2 * i], "%2hhx", &byte);

        for (int j = 0; j < 4; j++) {
            byte <<= 4;
            byte |= (hex_value.hex[2 * i + j + 1] < 'A' ?
                     hex_value.hex[2 * i + j + 1] - '0' :
                     hex_value.hex[2 * i + j + 1] - 'A' + 10);

            hex_value.binary[i * 4 + j / 8] |= byte >> (7 - (j % 8));
        }
    }

    return hex_value;
}

void print_binary(const unsigned char binary[BINARY_TO_HEX_SIZE]) {
    for (int i = 0; i < BINARY_TO_HEX_SIZE; i++) {
        if (i != 0 && (i % 8) == 0)
            printf(" ");

        if (binary[i] > 0)
            printf("%c", '1' + (binary[i] % 2) * ((binary[i] >> 1) > 0));
        else
            printf("%c", '0');
    }

    printf("\n");
}

void print_hexadecimal(const unsigned char hex[MAX_HEX_STRING_LENGTH / 2]) {
    for (size_t i = 0; i < strlen(hex) / 2; i++) {
        printf("%c%c", hex[i], hex[i + 1]);
        i++;
    }

    printf("\n");
}

int main(void) {
    Hexadecimal input_hex;
    printf("Enter a hexadecimal number: ");
    fgets(input_hex.hex, MAX_HEX_STRING_LENGTH, stdin);
    input_hex.hex[strcspn(input_hex.hex, "\n")] = '\0';

    Hexadecimal hex_value = {.hex = input_hex.hex};
    hex_value = hex_to_binary(hex_value);

    printf("Binary representation:\n");
    print_binary(hex_value.binary);
    printf("Hexadecimal representation:\n");
    print_hexadecimal(hex_value.hex);

    return EXIT_SUCCESS;
}