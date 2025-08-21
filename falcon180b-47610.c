//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1000

int main() {
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];
    int length;
    int i;
    int j;
    int hex_digit;
    int decimal_digit;
    int decimal_value;
    int valid_input = 0;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_LENGTH, stdin);
    length = strlen(input);

    // Remove leading/trailing whitespace
    for (i = 0; i < length; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            length--;
        }
    }

    // Check if input is valid hexadecimal
    for (i = 0; i < length; i++) {
        if (!isxdigit(input[i])) {
            printf("Invalid input: %s\n", input);
            return 1;
        }
    }

    valid_input = 1;

    // Convert hexadecimal to decimal
    j = 0;
    for (i = length - 1; i >= 0; i--) {
        hex_digit = tolower(input[i]) - '0';
        if (hex_digit > 9) {
            hex_digit = hex_digit - 7;
        }
        decimal_digit = hex_digit * 16;
        if (j + 1 >= MAX_LENGTH) {
            printf("Decimal number too large.\n");
            return 1;
        }
        output[j++] = decimal_digit + '0';
    }
    output[j] = '\0';

    // Print decimal number
    printf("Decimal equivalent: %s\n", output);

    return 0;
}