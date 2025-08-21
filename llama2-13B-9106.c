//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define BINARY_DIGITS 8
#define MAX_INPUT_SIZE 1024

// Structure to hold the binary representation of a number
typedef struct {
    unsigned int value: BINARY_DIGITS;
} binary_t;

// Function to convert a decimal number to binary
binary_t decimal_to_binary(int decimal) {
    binary_t binary;
    int i;

    // Initialize the binary representation with all zeros
    binary.value = 0;

    // Loop through the decimal representation
    for (i = 0; i < BINARY_DIGITS; i++) {
        // If the decimal digit is non-zero, add the corresponding binary digit to the representation
        if (decimal % 2) {
            binary.value |= (1 << i);
        }
        decimal /= 2;
    }

    return binary;
}

// Function to convert a binary number to decimal
int binary_to_decimal(binary_t binary) {
    int decimal = 0;
    int i;

    // Loop through the binary representation
    for (i = 0; i < BINARY_DIGITS; i++) {
        // If the binary digit is non-zero, add the corresponding decimal digit to the representation
        if (binary.value & (1 << i)) {
            decimal++;
        }
    }

    return decimal;
}

int main() {
    // Define some test cases
    int test_cases[] = {123, 456, 789, 0, 1, -1, 10, 20};
    int test_cases_len = sizeof(test_cases) / sizeof(int);

    // Initialize the binary converter
    binary_t decimal_binary;

    // Loop through the test cases
    for (int i = 0; i < test_cases_len; i++) {
        // Convert the test case to binary
        decimal_binary = decimal_to_binary(test_cases[i]);

        // Print the binary representation
        printf("Test case %d: %d (binary: %#x)\n", i, test_cases[i], decimal_binary.value);

        // Convert the binary representation back to decimal
        int decimal = binary_to_decimal(decimal_binary);

        // Print the decimal representation
        printf("Test case %d: %d (decimal: %d)\n", i, test_cases[i], decimal);
    }

    return 0;
}