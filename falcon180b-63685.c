//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the size of the input buffer
#define BUF_SIZE 100

// Define the maximum size of the binary string
#define MAX_BIN_SIZE 33

// Define the valid characters for the input string
char valid_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";

// Function to convert the input string to binary
void string_to_binary(char *input) {
    int i = 0, j = 0;
    char binary[MAX_BIN_SIZE];

    // Initialize the binary string with zeros
    memset(binary, '0', MAX_BIN_SIZE);

    // Convert each character to binary
    while (input[i]) {
        // Check if the character is valid
        if (strchr(valid_chars, tolower(input[i]))) {
            // Convert the character to binary
            int val = tolower(input[i]) - 'a';
            binary[j++] = (val >> 4) + '0';
            binary[j++] = (val & 0x0f) + '0';
        } else {
            // Invalid character found
            printf("Invalid character found!\n");
            exit(1);
        }
        i++;
    }

    // Print the binary string
    printf("Binary: %s\n", binary);
}

// Function to check if the input string is valid
int is_valid_input(char *input) {
    int i = 0;

    // Check each character in the input string
    while (input[i]) {
        // Check if the character is valid
        if (!strchr(valid_chars, tolower(input[i]))) {
            // Invalid character found
            return 0;
        }
        i++;
    }

    // All characters are valid
    return 1;
}

// Main function
int main() {
    char input[BUF_SIZE];

    // Get the input string from the user
    printf("Enter the input string: ");
    fgets(input, BUF_SIZE, stdin);

    // Remove the newline character from the input string
    input[strcspn(input, "\n")] = '\0';

    // Check if the input string is valid
    if (is_valid_input(input)) {
        // Convert the input string to binary
        string_to_binary(input);
    }

    return 0;
}