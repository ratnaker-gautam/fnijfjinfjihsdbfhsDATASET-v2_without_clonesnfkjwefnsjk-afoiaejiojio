//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_HEX_LEN 16

int main(void) {
    char input[MAX_HEX_LEN];
    int i = 0;
    int len = 0;
    int hex_len = 0;
    int dec_len = 0;
    char hex[MAX_HEX_LEN];
    char dec[MAX_HEX_LEN];
    char *endptr;
    int base = 0;

    // Prompt user for input
    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_HEX_LEN, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is valid hexadecimal
    for (i = 0; i < strlen(input); i++) {
        if (!isxdigit(input[i])) {
            printf("Invalid input. Please enter a valid hexadecimal number.\n");
            return 1;
        }
    }

    // Convert hexadecimal to decimal
    hex_len = strlen(input);
    strcpy(hex, input);
    dec_len = sprintf(dec, "%d", strtol(hex, &endptr, 16));

    // Check if input is too long for decimal representation
    if (dec_len > MAX_HEX_LEN) {
        printf("Input is too long for decimal representation.\n");
        return 1;
    }

    // Print results
    printf("Hexadecimal: %s\n", input);
    printf("Decimal: %s\n", dec);

    return 0;
}