//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to sanitize input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_LENGTH];
    int j = 0;
    
    for(int i = 0; input[i] != '\0' && i < MAX_LENGTH; i++) {
        // Allow only alphanumeric characters and spaces
        if(isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null terminate the sanitized string
    strcpy(input, sanitized); // Copy sanitized content back
}

// Function to get user input
void get_user_input(char *input, const char *prompt) {
    printf("%s: ", prompt);
    fgets(input, MAX_LENGTH, stdin);
    // Remove the newline character from input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

// Function to display processed input
void display_processed_input(const char *input) {
    printf("Processed Input: %s\n", input);
}

int main() {
    char user_input[MAX_LENGTH];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter some text. We will sanitize it for you.\n");

    get_user_input(user_input, "Enter text");

    // Original input printing for comparison
    printf("Original Input: %s\n", user_input);

    // Sanitize the input
    sanitize_input(user_input);

    // Show processed (sanitized) input
    display_processed_input(user_input);

    // Further processing, if needed
    printf("Would you like to enter another text? (yes/no): ");
    char choice[MAX_LENGTH];
    get_user_input(choice, "Your choice");

    while (strcasecmp(choice, "yes") == 0) {
        get_user_input(user_input, "Enter a new text");
        printf("Original Input: %s\n", user_input);
        sanitize_input(user_input);
        display_processed_input(user_input);
        printf("Would you like to enter another text? (yes/no): ");
        get_user_input(choice, "Your choice");
    }

    printf("Thank you for using the User Input Sanitizer!\n");

    return 0;
}