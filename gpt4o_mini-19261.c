//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define ALLOWED_CHARACTERS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"

typedef struct {
    char sanitizedInput[MAX_INPUT_SIZE];
} InputSanitizer;

void initializeSanitizer(InputSanitizer *sanitizer) {
    memset(sanitizer->sanitizedInput, 0, sizeof(sanitizer->sanitizedInput));
}

void greetUser() {
    printf("==============================================\n");
    printf("          Welcome to the Input Sanitizer     \n");
    printf("         (c) 2023 Your Company Name          \n");
    printf("==============================================\n");
}

void printInstructions() {
    printf("Please enter a string (max %d characters):\n", MAX_INPUT_SIZE - 1);
    printf("Only the following characters are allowed:\n");
    printf("  %s\n", ALLOWED_CHARACTERS);
}

void sanitizeInput(const char *input, InputSanitizer *sanitizer) {
    int index = 0;
    for (int i = 0; input[i] != '\0' && index < MAX_INPUT_SIZE - 1; i++) {
        if (strchr(ALLOWED_CHARACTERS, input[i]) != NULL) {
            sanitizer->sanitizedInput[index++] = input[i];
        }
    }
    sanitizer->sanitizedInput[index] = '\0'; // Null-terminate the sanitized string
}

void displaySanitizedInput(const InputSanitizer *sanitizer) {
    printf("Sanitized Input: %s\n", sanitizer->sanitizedInput);
}

int main() {
    InputSanitizer sanitizer;
    char userInput[MAX_INPUT_SIZE];

    greetUser();
    printInstructions();

    printf("> ");
    if (fgets(userInput, sizeof(userInput), stdin) != NULL) {
        // Remove trailing newline character if present
        userInput[strcspn(userInput, "\n")] = '\0';
        
        sanitizeInput(userInput, &sanitizer);
        displaySanitizedInput(&sanitizer);
    } else {
        printf("Error reading input. Please try again.\n");
        return EXIT_FAILURE;
    }

    printf("Thank you for using the Input Sanitizer!\n");
    printf("==============================================\n");
    
    return EXIT_SUCCESS;
}