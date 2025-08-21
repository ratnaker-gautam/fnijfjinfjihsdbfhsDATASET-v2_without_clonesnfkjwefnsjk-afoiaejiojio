//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: imaginative
#include <stdio.h>
#include <string.h>

// Constant definitions for binary and decimal bases
#define BASE_BINARY 2
#define BASE_DECIMAL 10

// Function to convert a binary number to decimal
int binary_to_decimal(char *binary_string) {
    int decimal_value = 0;
    int length = strlen(binary_string);

    // Iterate through the binary string in reverse order
    for (int i = length - 1; i >= 0; --i) {
        // Check if the current digit is 1
        if (binary_string[i] == '1') {
            // Add the corresponding power of 2 to the decimal value
            decimal_value += (1 << (length - i - 1));
        }
    }

    // Return the decimal value
    return decimal_value;
}

// Function to convert a decimal number to binary
char *decimal_to_binary(int decimal_number) {
    // Create a buffer to store the binary string
    char binary_string[33];

    // Initialize the buffer with zeros
    memset(binary_string, '0', 33);

    // Iterate through the binary string from right to left
    int index = 32;
    while (decimal_number > 0) {
        // Check if the current digit should be 1
        if (decimal_number % BASE_BINARY == 1) {
            binary_string[--index] = '1';
        }

        // Divide the decimal number by 2
        decimal_number /= BASE_BINARY;
    }

    // Return the binary string
    return binary_string;
}

int main() {
    // Initialize the binary and decimal numbers
    char binary_string[] = "10101110";
    int decimal_number = 170;

    // Convert the binary number to decimal
    int decimal_value = binary_to_decimal(binary_string);

    // Convert the decimal number to binary
    char *binary_representation = decimal_to_binary(decimal_number);

    // Print the results
    printf("Binary Number: %s\n", binary_string);
    printf("Decimal Value: %d\n", decimal_value);
    printf("Binary Representation of Decimal: %s\n", binary_representation);

    return 0;
}