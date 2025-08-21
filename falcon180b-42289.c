//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100
#define MAX_OUTPUT_SIZE 100

// Function prototypes
void convert_binary(char binary[MAX_OUTPUT_SIZE], char decimal[MAX_INPUT_SIZE]);
int binary_to_decimal(char binary[MAX_OUTPUT_SIZE]);

int main() {
    char decimal[MAX_INPUT_SIZE] = {'\0'};
    char binary[MAX_OUTPUT_SIZE] = {'\0'};

    // Prompt user for decimal input
    printf("Enter a decimal number: ");
    fgets(decimal, MAX_INPUT_SIZE, stdin);

    // Convert decimal to binary
    convert_binary(binary, decimal);

    // Print binary output
    printf("Binary representation: %s\n", binary);

    return 0;
}

// Converts decimal number to binary
void convert_binary(char binary[MAX_OUTPUT_SIZE], char decimal[MAX_INPUT_SIZE]) {
    int decimal_value = 0;

    // Initialize binary string with leading zeros
    for (int i = 0; i < MAX_OUTPUT_SIZE - 1; i++) {
        binary[i] = '0';
    }

    // Convert decimal to binary
    while (decimal[0]!= '\0') {
        if (isdigit(decimal[0])) {
            decimal_value = decimal[0] - '0';
        } else if (decimal[0] == '.') {
            // Handle decimal point
        } else {
            // Invalid input
            printf("Invalid input\n");
            exit(1);
        }

        // Append binary digit to string
        binary[MAX_OUTPUT_SIZE - 1 - binary_to_decimal(binary) - 1] = (decimal_value % 2) + '0';
        decimal_value /= 2;
    }
}

// Converts binary string to decimal
int binary_to_decimal(char binary[MAX_OUTPUT_SIZE]) {
    int decimal_value = 0;

    // Initialize decimal value with leading zeros
    for (int i = 0; i < MAX_OUTPUT_SIZE - 1; i++) {
        decimal_value *= 10;
    }

    // Convert binary to decimal
    for (int i = MAX_OUTPUT_SIZE - 1; i >= 0; i--) {
        if (binary[i] == '1') {
            decimal_value += 1;
        } else if (binary[i]!= '0') {
            // Invalid input
            printf("Invalid input\n");
            exit(1);
        }
    }

    return decimal_value;
}