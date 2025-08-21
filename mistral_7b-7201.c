//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

void print_hex(unsigned char hex) {
    if (hex >= 0 && hex <= 9) {
        putchar(hex + '0');
    } else {
        putchar((hex & 0xf) + 'a' - 10);
        hex >>= 4;
        putchar((hex & 0xf) + 'a' - 10);
    }
}

void convert_hex_to_binary(char hex[], char binary[]) {
    int i, j, n;
    unsigned char hex_value;

    n = strlen(hex);

    for (i = 0, j = 0; i < n; i++, j += 4) {
        sscanf(&hex[i], "%2hhx", &hex_value);

        binary[j] = '0';
        binary[j + 3] = '1' + (hex_value >> 4 & 0x0f);
        binary[j + 2] = '1' + (hex_value >> 3 & 0x01);
        binary[j + 1] = '1' + (hex_value >> 2 & 0x01);
        binary[j + 0] = '1' + (hex_value >> 1 & 0x01);
        binary[j + 4] = '1' + (hex_value & 0x01);
    }

    binary[n * 2 + 1] = '\0';
}

int main() {
    char input_hex[MAX_INPUT_SIZE], output_binary[MAX_INPUT_SIZE * 2 + 1];

    printf("Enter hexadecimal number: ");
    fgets(input_hex, MAX_INPUT_SIZE, stdin);

    input_hex[strcspn(input_hex, "\n")] = '\0';

    if (strlen(input_hex) % 2 != 0) {
        printf("Error: Invalid hexadecimal number.\n");
        return 1;
    }

    convert_hex_to_binary(input_hex, output_binary);

    printf("Hexadecimal: %s\n", input_hex);
    printf("Binary: ");

    for (int i = 0; i < strlen(output_binary); i++) {
        print_hex(output_binary[i]);
    }

    printf("\n");

    return 0;
}