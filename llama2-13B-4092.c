//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#define BINARY_CHAR_MAX  'F'
#define BINARY_CHAR_MIN  '0'

int main() {
    char binary_input[100];
    char decimal_output[100];
    int binary_length, decimal_length;
    int i, j;

    printf("Enter a binary number (up to 100 digits): ");
    fgets(binary_input, 100, stdin);

    // Check if the input is a valid binary number
    if (strchr(binary_input, '.')) {
        printf("Error: Binary numbers cannot have dots.\n");
        return 1;
    }

    // Convert the binary number to decimal
    binary_length = strlen(binary_input);
    decimal_length = 0;
    for (i = 0; i < binary_length; i++) {
        int temp = binary_input[i] - BINARY_CHAR_MIN;
        decimal_length++;
        decimal_output[decimal_length] = temp * pow(2, decimal_length - i - 1);
    }

    // Print the decimal equivalent
    printf("The decimal equivalent of %s is %s\n", binary_input, decimal_output);

    // Convert the decimal number to binary
    decimal_length = strlen(decimal_output);
    binary_length = 0;
    for (i = 0; i < decimal_length; i++) {
        int temp = decimal_output[i] / pow(2, binary_length);
        binary_length++;
        binary_input[binary_length] = temp + BINARY_CHAR_MIN;
    }

    // Print the binary equivalent
    printf("The binary equivalent of %s is %s\n", decimal_output, binary_input);

    return 0;
}