//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input
void sanitizeInput(char *input) {
    char sanitized[MAX_INPUT_LENGTH] = {0}; 
    int j = 0;

    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        // Allow only alphanumeric characters, space and some special characters
        if (isalnum(input[i]) || isspace(input[i]) || input[i] == '.' || input[i] == '-' || input[i] == ',') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Terminate the sanitized string
    strcpy(input, sanitized); // Copy sanitized string back to input
}

// Function to read user input
void readUserInput(char *input, size_t length) {
    printf("Enter your input: ");
    fgets(input, length, stdin);
    // Remove newline character read by fgets
    input[strcspn(input, "\n")] = 0;
}

// Function to display sanitized input
void displaySanitizedInput(const char *sanitized) {
    printf("Sanitized Input: %s\n", sanitized);
}

int main() {
    char userInput[MAX_INPUT_LENGTH];

    // Read user input
    readUserInput(userInput, sizeof(userInput));

    // Print original input
    printf("Original Input: %s\n", userInput);

    // Sanitize the input
    sanitizeInput(userInput);

    // Display sanitized version
    displaySanitizedInput(userInput);

    // Additional functionality: Checking if sanitized input is empty
    if (strlen(userInput) == 0) {
        printf("Warning: Your sanitized input is empty!\n");
    } else {
        printf("Thank you for your valid input!\n");
    }

    // Further processing can be added here
    // E.g., saving sanitized input to a file
    
    FILE *file = fopen("output.txt", "w");
    if (file != NULL) {
        fprintf(file, "Sanitized user input: %s\n", userInput);
        fclose(file);
        printf("Sanitized input has been saved to output.txt.\n");
    } else {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}