//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 100

bool is_valid_hexadecimal(char hex_char) {
    if (hex_char >= '0' && hex_char <= '9') {
        return true;
    } else if (hex_char >= 'A' && hex_char <= 'F') {
        return true;
    } else if (hex_char >= 'a' && hex_char <= 'f') {
        return true;
    } else {
        return false;
    }
}

int main() {
    char input[MAX_INPUT_SIZE] = {0};
    printf("Enter a hexadecimal number: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Validate input
    bool is_valid = true;
    for (int i = 0; i < strlen(input); i++) {
        if (!is_valid_hexadecimal(input[i])) {
            is_valid = false;
            break;
        }
    }

    if (!is_valid) {
        printf("Invalid input. Please enter a valid hexadecimal number.\n");
        return 1;
    }

    // Convert hexadecimal to decimal
    int decimal = 0;
    for (int i = strlen(input) - 1; i >= 0; i--) {
        if (input[i] >= '0' && input[i] <= '9') {
            decimal += input[i] - '0';
        } else if (input[i] >= 'A' && input[i] <= 'F') {
            decimal += input[i] - 'A' + 10;
        } else if (input[i] >= 'a' && input[i] <= 'f') {
            decimal += input[i] - 'a' + 10;
        }
    }

    printf("Decimal equivalent: %d\n", decimal);
    return 0;
}