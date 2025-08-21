//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

int main() {

    char input[MAX_INPUT_SIZE];
    char *binary_output = NULL;
    int input_size = 0;
    int binary_output_size = 0;

    // Get input from user
    printf("Enter a number to convert to binary: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Convert input to uppercase
    for (int i = 0; i < strlen(input); i++) {
        input[i] = toupper(input[i]);
    }

    // Check if input is a valid number
    if (!isdigit(input[0])) {
        printf("Invalid input. Please enter a number.\n");
        return 1;
    }

    // Convert input to binary
    binary_output = calloc(MAX_INPUT_SIZE, sizeof(char));
    input_size = strlen(input);

    while (input_size > 0) {
        int remainder = input[input_size - 1] - '0';
        binary_output_size = sprintf(binary_output + binary_output_size, "%d", remainder);
        input_size--;
    }

    // Print binary output
    printf("Binary output: %s\n", binary_output);

    // Free memory
    free(binary_output);

    return 0;
}