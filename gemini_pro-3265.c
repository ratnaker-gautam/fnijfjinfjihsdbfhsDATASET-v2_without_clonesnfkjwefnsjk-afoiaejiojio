//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1024

// Function to validate user input
int validateInput(char *input) {
    // Check if the input is empty
    if (strlen(input) == 0) {
        printf("Error: Input cannot be empty.\n");
        return 0;
    }

    // Check if the input contains any special characters
    for (int i = 0; i < strlen(input); i++) {
        if (!isalnum(input[i]) && input[i] != ' ' && input[i] != '_') {
            printf("Error: Input contains invalid characters.\n");
            return 0;
        }
    }

    // Check if the input is too long
    if (strlen(input) > MAX_INPUT_LENGTH) {
        printf("Error: Input is too long.\n");
        return 0;
    }

    // Input is valid
    return 1;
}

int main() {
    // Get user input
    char input[MAX_INPUT_LENGTH];
    printf("Enter your input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = 0;

    // Validate the user input
    int isValid = validateInput(input);

    // Print the result
    if (isValid) {
        printf("Input is valid.\n");
    } else {
        printf("Input is invalid.\n");
    }

    return 0;
}