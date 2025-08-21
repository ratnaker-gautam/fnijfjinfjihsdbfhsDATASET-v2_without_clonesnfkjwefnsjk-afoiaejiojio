//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NUM_CHARS 100
#define MAX_HEX_CHARS 3

int main(int argc, char *argv[]) {
    char input[MAX_NUM_CHARS];
    char hex[MAX_HEX_CHARS];
    int num_chars = 0;
    int i = 0;
    int j = 0;
    int decimal = 0;
    int hex_decimal = 0;
    int is_hex = 0;
    int is_valid_input = 1;

    printf("Enter a decimal number: ");
    fgets(input, MAX_NUM_CHARS, stdin);
    num_chars = strlen(input);

    if (num_chars == 0) {
        printf("Invalid input! Please enter a valid decimal number.\n");
        return 0;
    }

    for (i = 0; i < num_chars; i++) {
        if (!isdigit(input[i])) {
            is_valid_input = 0;
            break;
        }
    }

    if (!is_valid_input) {
        printf("Invalid input! Please enter a valid decimal number.\n");
        return 0;
    }

    if (num_chars > 1 && input[0] == '0') {
        is_hex = 1;
    }

    decimal = atoi(input);

    if (is_hex) {
        sprintf(hex, "0x%X", decimal);
    } else {
        sprintf(hex, "%d", decimal);
    }

    printf("Hexadecimal representation: %s\n", hex);

    return 0;
}