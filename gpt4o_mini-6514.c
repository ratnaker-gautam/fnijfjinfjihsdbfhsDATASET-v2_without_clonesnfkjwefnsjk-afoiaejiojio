//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to recursively sanitize the input
void sanitizeInput(char *input) {
    char sanitized[MAX_INPUT_LENGTH] = "";
    int j = 0;

    // Traverse through the input string
    for (int i = 0; i < strlen(input); i++) {
        // Check if character is alphanumeric
        if (isalnum(input[i])) {
            sanitized[j++] = input[i];
        }
    }

    // Null terminate the sanitized string
    sanitized[j] = '\0';

    // If sanitized string is empty, ask for input again
    if (strlen(sanitized) == 0) {
        printf("Invalid input. Please enter a valid alphanumeric string: ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        // Remove trailing newline character if present
        input[strcspn(input, "\n")] = '\0';
        sanitizeInput(input); // Recursive call
    } else {
        // Copy the sanitized string back to the input
        strcpy(input, sanitized);
    }
}

// Main function to run the program
int main() {
    char userInput[MAX_INPUT_LENGTH];

    // Prompt for user input
    printf("Enter a string (only alphanumeric characters will be retained): ");
    fgets(userInput, MAX_INPUT_LENGTH, stdin);

    // Remove trailing newline character if present
    userInput[strcspn(userInput, "\n")] = '\0';

    // Sanitize the user input
    sanitizeInput(userInput);

    // Display the sanitized output
    printf("Sanitized output: %s\n", userInput);

    return 0;
}