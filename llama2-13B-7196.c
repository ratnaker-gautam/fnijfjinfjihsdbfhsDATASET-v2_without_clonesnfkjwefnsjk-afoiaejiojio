//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BIN_DIGITS 8
#define OCT_DIGITS 3
#define HEX_DIGITS 4

// Function to convert binary to decimal
int binary_to_decimal(char binary[BIN_DIGITS]) {
    int decimal = 0;
    for (int i = 0; i < BIN_DIGITS; i++) {
        decimal += (binary[i] - '0') * pow(2, BIN_DIGITS - i - 1);
    }
    return decimal;
}

// Function to convert octal to decimal
int octal_to_decimal(char octal[OCT_DIGITS]) {
    int decimal = 0;
    for (int i = 0; i < OCT_DIGITS; i++) {
        decimal += (octal[i] - '0') * pow(8, OCT_DIGITS - i - 1);
    }
    return decimal;
}

// Function to convert hex to decimal
int hex_to_decimal(char hex[HEX_DIGITS]) {
    int decimal = 0;
    for (int i = 0; i < HEX_DIGITS; i++) {
        decimal += (hex[i] - '0') * pow(16, HEX_DIGITS - i - 1);
    }
    return decimal;
}

int main() {
    // Convert binary to decimal
    char binary[] = "1101010";
    int decimal = binary_to_decimal(binary);
    printf("Binary: %s\nDecimal: %d\n", binary, decimal);

    // Convert octal to decimal
    char octal[] = "123";
    decimal = octal_to_decimal(octal);
    printf("Octal: %s\nDecimal: %d\n", octal, decimal);

    // Convert hex to decimal
    char hex[] = "AF";
    decimal = hex_to_decimal(hex);
    printf("Hex: %s\nDecimal: %d\n", hex, decimal);

    return 0;
}