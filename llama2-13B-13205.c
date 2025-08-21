//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_SIZE 1024
#define MAX_BIT_LENGTH 32

// Structure to hold the binary data and its corresponding ASCII representation
typedef struct {
    char binary[MAX_INPUT_SIZE];
    char ascii[MAX_INPUT_SIZE];
} binary_data;

// Function to convert binary to ASCII
void binary_to_ascii(binary_data *binary) {
    int i, j;
    char ascii_char;

    // Initialize the ASCII representation with spaces
    for (i = 0; i < MAX_INPUT_SIZE; i++) {
        binary->ascii[i] = ' ';
    }

    // Iterate over the binary data
    for (i = 0; i < MAX_INPUT_SIZE; i++) {
        // Check if the current bit is 1
        if (binary->binary[i] == 1) {
            // If it is, add the corresponding ASCII character to the ASCII representation
            ascii_char = (i % 2 == 0) ? '0' : '1';
            binary->ascii[i] = ascii_char;
        }
    }
}

// Function to convert ASCII to binary
void ascii_to_binary(binary_data *ascii) {
    int i, j;
    char binary_char;

    // Initialize the binary representation with 0s
    for (i = 0; i < MAX_INPUT_SIZE; i++) {
        ascii->binary[i] = 0;
    }

    // Iterate over the ASCII representation
    for (i = 0; i < MAX_INPUT_SIZE; i++) {
        // Check if the current ASCII character is a space or not
        if (ascii->ascii[i] == ' ') {
            // If it is, skip to the next character
            continue;
        }

        // Otherwise, add the corresponding binary character to the binary representation
        binary_char = (ascii->ascii[i] - '0');
        ascii->binary[i] = (binary_char << (j * 2)) & 0x03;
        j++;

        // If the current character is not the last one, shift the binary representation
        // to the right by one bit
        if (i < MAX_INPUT_SIZE - 1) {
            for (j = 0; j < (MAX_BIT_LENGTH - 1); j++) {
                ascii->binary[i + j] = ascii->binary[i + j] >> 1;
            }
        }
    }
}

int main() {
    // Create a binary_data structure to hold the input data
    binary_data binary;

    // Read the input data from the user
    printf("Enter a binary string (max. 1024 characters): ");
    fgets(binary.binary, MAX_INPUT_SIZE, stdin);

    // Convert the binary data to ASCII
    binary_to_ascii(&binary);

    // Print the ASCII representation
    printf("ASCII representation of the binary string: ");
    for (int i = 0; i < MAX_INPUT_SIZE; i++) {
        printf("%c", binary.ascii[i]);
    }

    // Ask the user if they want to convert the ASCII data back to binary
    printf("Do you want to convert the ASCII data back to binary? (y/n): ");
    char input;
    scanf(" %c", &input);

    // If the user answers yes, convert the ASCII data back to binary
    if (input == 'y') {
        // Convert the ASCII data back to binary
        ascii_to_binary(&binary);

        // Print the binary representation
        printf("Binary representation of the ASCII string: ");
        for (int i = 0; i < MAX_INPUT_SIZE; i++) {
            printf("%d", binary.binary[i]);
        }
    }

    return 0;
}