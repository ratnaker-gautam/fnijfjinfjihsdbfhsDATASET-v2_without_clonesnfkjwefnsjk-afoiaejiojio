//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

void sanitize_input(const char *input, char *output) {
    int j = 0;  // Index for output

    printf("\nSanitizing input...\n");
    // Iterate over each character in the input string
    for (int i = 0; i < strlen(input); i++) {
        // Check if the character is an alphabetic character
        if (isalpha(input[i])) {
            output[j++] = input[i];  // Add to output if valid
        } else {
            printf("Removed invalid character: '%c' at position %d\n", input[i], i);
        }
    }

    output[j] = '\0'; // Null-terminate the output string
}

void display_intro() {
    printf("=========================================\n");
    printf("       Welcome to the Input Sanitizer!  \n");
    printf("=========================================\n");
    printf("Please enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char sanitized[MAX_INPUT_LENGTH];

    display_intro();

    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if it's there
        input[strcspn(input, "\n")] = 0; 

        // Perform the sanitization
        sanitize_input(input, sanitized);

        // Display the sanitized output
        printf("\nOriginal Input: '%s'\n", input);
        printf("Sanitized Output: '%s'\n", sanitized);
    } else {
        printf("Error reading input. Please try again.\n");
    }

    printf("\nThank you for using the Input Sanitizer!\n");
    printf("=========================================\n");
    return 0;
}