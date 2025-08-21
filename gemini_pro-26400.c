//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>

// Define the maximum number of digits in a binary representation
#define MAX_BINARY_DIGITS 64

// Define the maximum number of characters in a string representation of a binary number
#define MAX_STRING_LENGTH 128

// Define the lookup table for converting binary digits to characters
static const char *binary_to_string_table[] = {
    "0", "1", "10", "11", "100", "101", "110", "111",
    "1000", "1001", "1010", "1011", "1100", "1101", "1110", "1111",
};

// Define the lookup table for converting characters to binary digits
static const uint8_t string_to_binary_table[] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 10, 11, 12, 13, 14, 15,
};

// Convert a binary number to a string representation
char *binary_to_string(uint64_t binary_number) {
    char *string_representation = malloc(MAX_STRING_LENGTH * sizeof(char));
    if (string_representation == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for string representation.\n");
        exit(1);
    }

    int index = 0;
    while (binary_number != 0) {
        uint8_t digit = binary_number & 0x0F;
        strcpy(string_representation + index, binary_to_string_table[digit]);
        index += strlen(binary_to_string_table[digit]);
        binary_number >>= 4;
    }

    string_representation[index] = '\0';

    return string_representation;
}

// Convert a string representation of a binary number to a binary number
uint64_t string_to_binary(char *string_representation) {
    uint64_t binary_number = 0;
    int length = strlen(string_representation);

    for (int i = 0; i < length; i++) {
        uint8_t digit = string_representation[i] - '0';
        binary_number <<= 4;
        binary_number |= string_to_binary_table[digit];
    }

    return binary_number;
}

// Print a binary number in a human-readable format
void print_binary(uint64_t binary_number) {
    char *string_representation = binary_to_string(binary_number);
    printf("%s\n", string_representation);
    free(string_representation);
}

// Test the binary converter
int main() {
    // Test converting a binary number to a string representation
    uint64_t binary_number = 0x123456789ABCDEF0;
    char *string_representation = binary_to_string(binary_number);
    printf("Binary number: %016llX\n", binary_number);
    printf("String representation: %s\n", string_representation);
    free(string_representation);

    // Test converting a string representation of a binary number to a binary number
    string_representation = "1010101010101010101010101010101010101010101010101010101010101010";
    binary_number = string_to_binary(string_representation);
    printf("String representation: %s\n", string_representation);
    printf("Binary number: %016llX\n", binary_number);

    return 0;
}