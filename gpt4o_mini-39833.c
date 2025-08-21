//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void dec2bin(int decimal, char *binary) {
    char temp[32] = {0};
    int index = 0;

    if (decimal == 0) {
        strcpy(binary, "0");
        return;
    }

    while (decimal > 0) {
        temp[index++] = (decimal % 2) + '0';
        decimal /= 2;
    }
    temp[index] = '\0';

    // Reverse the string
    for (int i = 0; i < index; i++) {
        binary[i] = temp[index - 1 - i];
    }
    binary[index] = '\0';
}

int bin2dec(const char *binary) {
    int decimal = 0;
    int base = 1;
    int length = strlen(binary);

    for (int i = length - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal += base;
        }
        base *= 2;
    }
    return decimal;
}

void displayHelp() {
    printf("Cryptic Binary Converter v1.0\n");
    printf("Usage:\n");
    printf("  1. Convert Decimal to Binary: Enter a decimal number.\n");
    printf("  2. Convert Binary to Decimal: Enter a binary number.\n");
    printf("  3. Type 'exit' to quit.\n");
}

int main() {
    char input[64];
    char binary[64];
    int decimal;

    displayHelp();

    while (1) {
        printf("\nInput (decimal/binary): ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye!\n");
            break;
        }

        // Check if it's a decimal number
        char *endptr;
        decimal = strtol(input, &endptr, 10);
        
        if (*endptr == '\0') { // If successful conversion
            dec2bin(decimal, binary);
            printf("Decimal: %d -> Binary: %s\n", decimal, binary);
        } else { // Try to convert from binary
            decimal = bin2dec(input);
            printf("Binary: %s -> Decimal: %d\n", input, decimal);
        }
    }

    return 0;
}