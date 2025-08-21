//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 1000
#define MAX_OUTPUT_LENGTH 1000

// Function to convert decimal to binary
void decimal_to_binary(char* input, char* output) {
    int i = 0, j = 0;
    int input_length = strlen(input);
    int output_length = 0;

    // Check if input is a valid decimal number
    for (i = 0; i < input_length; i++) {
        if (!isdigit(input[i])) {
            printf("Error: Input must be a valid decimal number.\n");
            exit(1);
        }
    }

    // Convert decimal to binary
    while (input_length > 0) {
        output[output_length++] = input[--input_length] - '0';
    }

    // Add leading zeros if necessary
    while (output_length < 8) {
        output[output_length++] = '0';
    }

    // Reverse the output string
    for (i = 0, j = output_length - 1; i < j; i++, j--) {
        char temp = output[i];
        output[i] = output[j];
        output[j] = temp;
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_OUTPUT_LENGTH];

    // Prompt user for input
    printf("Enter a decimal number: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert decimal to binary
    decimal_to_binary(input, output);

    // Print the output
    printf("Binary: %s\n", output);

    return 0;
}