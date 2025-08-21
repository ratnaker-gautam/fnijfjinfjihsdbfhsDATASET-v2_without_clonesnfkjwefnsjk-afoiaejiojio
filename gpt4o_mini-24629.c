//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"

void sanitizeInput(const char *input, char *sanitizedOutput) {
    int j = 0; // index for sanitized output
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_SIZE - 1; i++) {
        // Check if the character is allowed
        if (strchr(ALLOWED_CHARACTERS, input[i]) != NULL) {
            sanitizedOutput[j++] = input[i]; // Add to sanitized output
        } else {
            printf("!! Shock!! Unallowed character detected: '%c'\n", input[i]);
        }
    }
    sanitizedOutput[j] = '\0'; // Null-terminate the sanitized string
}

int main() {
    char rawInput[MAX_INPUT_SIZE];
    char sanitizedOutput[MAX_INPUT_SIZE];

    printf("Please enter some input (up to %d characters):\n", MAX_INPUT_SIZE - 1);
    
    // Read user input
    if (fgets(rawInput, sizeof(rawInput), stdin) != NULL) {
        // Remove newline character, if present
        rawInput[strcspn(rawInput, "\n")] = 0;

        // Sanitize the input
        sanitizeInput(rawInput, sanitizedOutput);

        printf("Raw Input: %s\n", rawInput);
        printf("Sanitized Output: %s\n", sanitizedOutput);
        
        // Check if sanitized output is empty
        if (strlen(sanitizedOutput) == 0) {
            printf("!! Warning !! No allowed characters found in input.\n");
        } else {
            printf("Thank you for your input! It's been sanitized.\n");
        }
    } else {
        printf("!! Error !! Failed to read input. Please try again.\n");
    }

    return 0;
}