//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function prototypes
void sanitizeInput(char *input, char *sanitized);
void showInstructions();
int getInput(char *buffer);

int main() {
    char userInput[MAX_INPUT_LENGTH];
    char sanitizedInput[MAX_INPUT_LENGTH];

    showInstructions();

    while (1) {
        printf("\nEnter your input (or type 'exit' to quit): ");
        
        if (getInput(userInput) == -1) {
            printf("Error reading input.\n");
            continue;
        }

        // Exit condition
        if (strcmp(userInput, "exit") == 0) {
            printf("Exiting... Goodbye!\n");
            break;
        }

        sanitizeInput(userInput, sanitizedInput);
        printf("Sanitized Input: %s\n", sanitizedInput);
    }

    return 0;
}

// Function to sanitize the input by removing unwanted characters
void sanitizeInput(char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate sanitized string
}

// Function to display instructions to the user
void showInstructions() {
    printf("Welcome to the C User Input Sanitizer!\n");
    printf("This program will help you sanitize your input.\n");
    printf("Only alphanumeric characters and spaces will be retained.\n");
    printf("Type 'exit' when you want to end the program.\n");
}

// Function to read user input safely
int getInput(char *buffer) {
    if (fgets(buffer, MAX_INPUT_LENGTH, stdin) == NULL) {
        return -1; // Return -1 on error
    }

    // Remove newline character if present
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }

    return 0; // Return 0 on success
}