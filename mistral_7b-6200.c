//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_INPUT_SIZE 100

void print_hex(unsigned char hex) {
    if (hex > 9)
        printf("%c", hex + 'A' - 10);
    else
        printf("%d", hex);
}

void hex_string_to_bin(const char *hex_str, unsigned char *bin_arr, int len) {
    int i, j;
    unsigned char hex_val;

    for (i = 0; i < len; i++) {
        if (sscanf(hex_str + i * 2, "%2hhx", &hex_val) != 1)
            break;

        for (j = 0; j < 4; j++) {
            bin_arr[i * 4 + j] = (hex_val >> (3 * (3 - j))) & 1;
        }
    }
}

void bin_to_decimal(unsigned char *bin_arr, int len, unsigned int *decimal) {
    int i, j;
    unsigned int temp, total = 0;

    for (i = len - 1; i >= 0; i--) {
        temp = total << 1;
        temp |= bin_arr[i];
        total = temp;
    }

    *decimal = total;
}

int main(void) {
    char input_hex[MAX_INPUT_SIZE];
    unsigned char bin_arr[MAX_INPUT_SIZE * 4];
    unsigned int decimal;

    printf("Enter a hexadecimal number: ");
    fgets(input_hex, MAX_INPUT_SIZE, stdin);

    // Remove the newline character from the input
    input_hex[strcspn(input_hex, "\n")] = '\0';

    // Convert hex string to binary array
    hex_string_to_bin(input_hex, bin_arr, strlen(input_hex) / 2);

    // Convert binary array to decimal number
    bin_to_decimal(bin_arr, strlen(input_hex) / 2, &decimal);

    printf("Decimal equivalent of the hexadecimal number is: %u\n", decimal);

    return 0;
}