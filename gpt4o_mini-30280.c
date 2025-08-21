//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;

    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        if (isalnum(input[i]) || isspace(input[i]) || input[i] == '-') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';
    strcpy(input, sanitized);
}

// Function to read input from the user
void read_input(char *prompt, char *input) {
    printf("%s", prompt);
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove the newline character
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    sanitize_input(input);
}

// Function to validate sanitized input
int validate_input(const char *input) {
    // Check if input is not empty
    if (strlen(input) == 0) {
        return 0;   // Invalid
    }
    
    // Additional custom validation can go here
    return 1;       // Valid
}

// Main program
int main() {
    char user_input[MAX_INPUT_LENGTH];

    printf("Welcome to the User Input Sanitizer!\n");
    
    read_input("Please enter your input: ", user_input);

    if (validate_input(user_input)) {
        printf("Sanitized Input: \"%s\"\n", user_input);
    } else {
        printf("Invalid input. Please try again.\n");
    }

    // Demonstrate multiple inputs
    for (int i = 0; i < 3; i++) {
        read_input("Enter another line of input: ", user_input);

        if (validate_input(user_input)) {
            printf("Sanitized Input: \"%s\"\n", user_input);
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }

    printf("Thank you for using the User Input Sanitizer!\n");
    return 0;
}