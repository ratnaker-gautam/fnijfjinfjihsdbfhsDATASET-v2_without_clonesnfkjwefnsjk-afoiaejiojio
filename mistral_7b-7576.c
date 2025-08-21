//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to check if a given character is a valid binary digit (0 or 1)
bool is_valid_binary_digit(char c) {
    return (c == '0' || c == '1');
}

// Function to check if a given string is a valid binary number
bool is_valid_binary_number(const char *str) {
    int i;
    bool valid = true;

    // Check if the string is empty
    if (strlen(str) == 0) {
        valid = false;
    }

    // Check each character in the string
    for (i = 0; i < strlen(str) && valid; i++) {
        // Check if the character is a valid binary digit
        if (!is_valid_binary_digit(str[i])) {
            valid = false;
        }
    }

    // If the string is empty or contains an invalid digit, it's not valid
    return valid;
}

// Function to convert a binary number string to decimal
int binary_to_decimal(const char *str) {
    int decimal = 0;
    int power = 0;

    // Check if the string is valid binary number
    if (!is_valid_binary_number(str)) {
        fprintf(stderr, "Error: %s is not a valid binary number.\n", str);
        exit(1);
    }

    // Convert each digit in the binary number to decimal and add to the result
    for (int i = strlen(str) - 1; i >= 0; i--) {
        if (str[i] == '1') {
            decimal += pow(2, power);
        }
        power++;
    }

    return decimal;
}

int main() {
    char binary_string[100];

    printf("Enter a binary number: ");
    fgets(binary_string, sizeof(binary_string), stdin);

    // Remove the newline character from the input
    binary_string[strcspn(binary_string, "\n")] = '\0';

    // Convert the binary number to decimal and print the result
    printf("The decimal equivalent of %s is %d\n", binary_string, binary_to_decimal(binary_string));

    return 0;
}