//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 1000

int main() {
    char input[MAX_INPUT_LENGTH];
    char hex_output[MAX_INPUT_LENGTH*2+1];
    char binary_output[MAX_INPUT_LENGTH*8+1];
    char decimal_output[MAX_INPUT_LENGTH*3+1];
    int input_length, i, j;
    int decimal_value, binary_value;

    printf("Enter a string of up to %d characters: ", MAX_INPUT_LENGTH-1);
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input_length = strlen(input);

    for (i = 0; i < input_length; i++) {
        if (isalpha(input[i])) {
            input[i] = toupper(input[i]);
        } else if (!isalnum(input[i])) {
            input[i] = '\0';
        }
    }

    printf("Hexadecimal: ");
    for (i = 0, j = 0; i < input_length; i++) {
        if (input[i]!= '\0') {
            sprintf(&hex_output[j], "%02X", input[i]);
            j += 2;
        }
    }
    hex_output[j] = '\0';
    printf("%s\n", hex_output);

    printf("Binary: ");
    for (i = 0, j = 0; i < input_length; i++) {
        if (input[i]!= '\0') {
            sprintf(&binary_output[j], "%08b", input[i]);
            j += 8;
        }
    }
    binary_output[j] = '\0';
    printf("%s\n", binary_output);

    printf("Decimal: ");
    for (i = 0, j = 0; i < input_length; i++) {
        if (input[i]!= '\0') {
            decimal_value = input[i];
            while (decimal_value > 0) {
                binary_value = decimal_value % 2;
                sprintf(&decimal_output[j], "%d", binary_value);
                j++;
                decimal_value /= 2;
            }
        }
    }
    decimal_output[j] = '\0';
    printf("%s\n", decimal_output);

    return 0;
}