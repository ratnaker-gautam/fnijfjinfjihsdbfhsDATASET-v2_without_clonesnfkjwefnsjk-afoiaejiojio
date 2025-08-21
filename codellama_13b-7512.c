//Code Llama-13B DATASET v1.0 Category: Hexadecimal Converter ; Style: portable
/*
 * hexadecimal_converter.c
 *
 * A simple program that converts decimal to hexadecimal and hexadecimal to decimal.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LEN 256
#define MAX_HEX_DIGITS 8

int convert_decimal_to_hexadecimal(int decimal) {
    char hexadecimal[MAX_HEX_DIGITS + 1];
    sprintf(hexadecimal, "%x", decimal);
    return hexadecimal;
}

int convert_hexadecimal_to_decimal(char *hexadecimal) {
    int decimal = strtol(hexadecimal, NULL, 16);
    return decimal;
}

int main() {
    char input[MAX_INPUT_LEN];
    char *endptr;
    int decimal;

    printf("Enter a decimal number: ");
    fgets(input, MAX_INPUT_LEN, stdin);
    decimal = strtol(input, &endptr, 10);

    if (*endptr == '\n') {
        printf("The hexadecimal representation of %d is %x\n", decimal, convert_decimal_to_hexadecimal(decimal));
    } else {
        printf("Invalid input\n");
    }

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_INPUT_LEN, stdin);
    decimal = convert_hexadecimal_to_decimal(input);

    if (decimal != 0) {
        printf("The decimal representation of %s is %d\n", input, decimal);
    } else {
        printf("Invalid input\n");
    }

    return 0;
}