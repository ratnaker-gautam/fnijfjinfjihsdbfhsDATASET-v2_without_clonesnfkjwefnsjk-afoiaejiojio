//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define ALLOWED_CHARS "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 "
#define EXIT_COMMAND "exit"

void welcomeMessage() {
    printf("===================================\n");
    printf("  Welcome to the Safe Input Probe  \n");
    printf("===================================\n");
    printf("Type your input safely (type 'exit' to quit):\n");
}

void sanitizeInput(const char *input, char *sanitized) {
    int index = 0;
    
    for (int i = 0; input[i] != '\0' && index < MAX_INPUT_LENGTH - 1; i++) {
        // Check if character is allowed
        if (strchr(ALLOWED_CHARS, input[i])) {
            sanitized[index++] = input[i];
        } else {
            // Replace disallowed characters with space
            sanitized[index++] = ' ';
        }
    }
    sanitized[index] = '\0';  // Null-terminate the sanitized string
}

void getInput(char *sanitizedInput) {
    char rawInput[MAX_INPUT_LENGTH];
    
    // Read input from the user
    printf("> ");
    fgets(rawInput, MAX_INPUT_LENGTH, stdin);
    
    // Remove the newline character if present
    rawInput[strcspn(rawInput, "\n")] = 0;

    // Sanitize the input
    sanitizeInput(rawInput, sanitizedInput);
}

int main() {
    char sanitizedInput[MAX_INPUT_LENGTH];
    
    // Display the welcome message
    welcomeMessage();
    
    while (1) {
        getInput(sanitizedInput);

        // Check if the user wants to exit
        if (strcasecmp(sanitizedInput, EXIT_COMMAND) == 0) {
            printf("Exiting the Safe Input Probe. Goodbye!\n");
            break;
        }

        // Display the sanitized input
        printf("Sanitized Input: \"%s\"\n", sanitizedInput);
        
        // You can add more processing logic for sanitizedInput here if needed.
    }
    
    return 0;
}