//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define SAFE_STRING_LENGTH 256

// Function declarations
void sanitizeInput(char *input, char *sanitized);
void displayWelcomeMessage();
void displayInstructions();
void clearBuffer();

int main() {
    char userInput[MAX_INPUT_LENGTH];
    char sanitizedInput[SAFE_STRING_LENGTH];

    displayWelcomeMessage();
    
    while (1) {
        displayInstructions();

        // Get user input
        printf("Enter your text (or type 'exit' to quit): ");
        fgets(userInput, MAX_INPUT_LENGTH, stdin);
        clearBuffer(); // Clear any excess input in buffer for safety

        // Check for exit condition
        if (strncmp(userInput, "exit", 4) == 0) {
            printf("🌟 Thank you for using the input sanitizer! Have a great day! 🌟\n");
            break; // Exit the program
        }

        // Sanitize the input
        sanitizeInput(userInput, sanitizedInput);
        printf("✨ Your sanitized input is: \"%s\"\n", sanitizedInput);
    }

    return 0;
}

// Function to sanitize the input
void sanitizeInput(char *input, char *sanitized) {
    int j = 0; // Index for sanitized string

    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        // Allow only certain characters: alphanumeric and spaces
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i]; // Add valid character to sanitized output
        }
        // You could also add more conditions here to allow punctuation, etc.
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

// Function to display a welcome message
void displayWelcomeMessage() {
    printf("🎉 Welcome to the Ultimate User Input Sanitizer! 🎉\n");
    printf("Your safety is our priority, let’s keep things fun and secure!\n");
}

// Function to display user instructions
void displayInstructions() {
    printf("\n📜 Instructions:\n");
    printf("1. Type in your text and press ENTER.\n");
    printf("2. Unsafe characters will be filtered out, leaving you with a clean input.\n");
    printf("3. Type 'exit' to leave the program at any time.\n");
}

// Function to clear the standard input buffer
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Consume extra characters
}