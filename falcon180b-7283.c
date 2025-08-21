//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define HEX_DIGITS "0123456789abcdef"
#define DEC_DIGITS "0123456789"

int main(int argc, char *argv[]) {
    char input[MAX_LINE_LENGTH];
    char hex_output[MAX_LINE_LENGTH];
    char dec_output[MAX_LINE_LENGTH];
    bool is_hex = false;
    bool is_dec = false;
    bool is_error = false;

    printf("Welcome to the C Hexadecimal Converter!\n");
    printf("Enter a hexadecimal number or a decimal number to convert:\n");

    fgets(input, MAX_LINE_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    if (strlen(input) == 0) {
        printf("Error: Input cannot be empty.\n");
        is_error = true;
    }

    if (strspn(input, HEX_DIGITS) == strlen(input)) {
        is_hex = true;
        is_dec = false;
    } else if (strspn(input, DEC_DIGITS) == strlen(input)) {
        is_hex = false;
        is_dec = true;
    } else {
        printf("Error: Invalid input.\n");
        is_error = true;
    }

    if (!is_error) {
        if (is_hex) {
            sprintf(dec_output, "%d", strtol(input, NULL, 16));
            sprintf(hex_output, "%s", input);
        } else if (is_dec) {
            sprintf(hex_output, "%x", strtol(input, NULL, 0));
            sprintf(dec_output, "%d", strtol(input, NULL, 0));
        }

        printf("Input: %s\n", input);
        printf("Hexadecimal: %s\n", hex_output);
        printf("Decimal: %s\n", dec_output);
    }

    return 0;
}