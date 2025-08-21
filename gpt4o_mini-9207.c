//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize input by removing invalid characters
void sanitizeInput(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;

    for (int i = 0; i < strlen(input); i++) {
        // Allow only alphanumeric characters and spaces
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';
    strcpy(input, sanitized);
}

// Function to read input from the user and sanitize it
void getUserInput(char *prompt, char *inputBuffer, int bufferLength) {
    printf("%s", prompt);
    if (fgets(inputBuffer, bufferLength, stdin)) {
        // Remove trailing newline
        inputBuffer[strcspn(inputBuffer, "\n")] = 0;
        sanitizeInput(inputBuffer);
    } else {
        fprintf(stderr, "Error reading input\n");
        exit(EXIT_FAILURE);
    }
}

// Function to simulate a user input scenario
void simulateUserInput() {
    char userInput[MAX_INPUT_LENGTH];

    while (1) {
        getUserInput("Please enter your command (type 'exit' to quit): ", userInput, sizeof(userInput));

        // Exit condition
        if (strcmp(userInput, "exit") == 0) {
            printf("Exiting the program...\n");
            break;
        } else if (strcmp(userInput, "") == 0) {
            printf("No input provided, please try again.\n");
            continue;
        }

        printf("You entered a sanitized version: %s\n", userInput);
        // Further processing of the sanitized input can be implemented here
    }
}

int main() {
    printf("Welcome to the User Input Sanitizer Program!\n");
    simulateUserInput();
    return 0;
}