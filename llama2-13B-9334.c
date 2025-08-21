//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: careful
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_OUTPUT_LENGTH 1024

// Structure to hold the binary data
typedef struct {
    uint8_t data[MAX_INPUT_LENGTH];
    size_t length;
} binary_data_t;

// Function to convert decimal to binary
binary_data_t decimal_to_binary(uint32_t decimal) {
    binary_data_t binary;
    uint8_t temp;

    // Initialize the binary data structure
    binary.length = 0;
    binary.data[0] = 0;

    // Loop until the decimal value is 0
    while (decimal != 0) {
        // Divide the decimal value by 2
        temp = decimal % 2;

        // Add the remainder to the binary data
        binary.data[binary.length++] = temp;

        // Shift the decimal value left by 1 bit
        decimal >>= 1;
    }

    // Return the binary data
    return binary;
}

// Function to convert binary to decimal
uint32_t binary_to_decimal(binary_data_t binary) {
    uint32_t decimal = 0;
    size_t i;

    // Loop through the binary data
    for (i = 0; i < binary.length; i++) {
        // Add the binary value to the decimal value
        decimal += (uint32_t)binary.data[i] * (1 << (8 * i));
    }

    // Return the decimal value
    return decimal;
}

int main() {
    // Example usage of the decimal to binary function
    uint32_t decimal = 123;
    binary_data_t binary = decimal_to_binary(decimal);
    printf("Binary representation of 123: %s\n", binary.data);

    // Example usage of the binary to decimal function
    binary_data_t binary2 = {0, 0};
    binary2.data[0] = 1;
    binary2.data[1] = 0;
    binary2.length = 2;
    uint32_t decimal2 = binary_to_decimal(binary2);
    printf("Decimal representation of %s: %d\n", binary2.data, decimal2);

    return 0;
}