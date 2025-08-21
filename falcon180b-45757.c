//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define MAX_OUTPUT_LENGTH 200

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_OUTPUT_LENGTH];
    int i, j, len, is_valid;

    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    len = strlen(input);

    // Remove leading/trailing whitespaces
    for (i = 0; i < len; i++) {
        if (isspace(input[i])) {
            input[i] = '\0';
            len--;
        }
    }

    // Check if input is valid hexadecimal
    is_valid = 1;
    for (i = 0; i < len; i++) {
        if (!isxdigit(input[i])) {
            is_valid = 0;
            break;
        }
    }

    if (!is_valid) {
        printf("Invalid hexadecimal number\n");
        return 1;
    }

    // Convert hexadecimal to decimal
    for (i = 0, j = 0; i < len; i++) {
        if (isdigit(input[i])) {
            output[j++] = input[i];
        } else {
            char hex = tolower(input[i]);
            if (hex >= '0' && hex <= '9') {
                output[j++] = hex - '0';
            } else {
                output[j++] = hex - 'a' + 10;
            }
        }
    }
    output[j] = '\0';

    // Reverse the order of the decimal digits
    for (i = 0, j = strlen(output) - 1; i < j; i++, j--) {
        char temp = output[i];
        output[i] = output[j];
        output[j] = temp;
    }

    // Print the decimal number
    printf("Decimal equivalent: %s\n", output);

    return 0;
}