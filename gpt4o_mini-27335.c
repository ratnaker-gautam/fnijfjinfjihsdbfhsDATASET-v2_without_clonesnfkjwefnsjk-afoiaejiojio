//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Function to sanitize input by removing unwanted characters
void sanitize_input(char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        // Allow only letters, digits, and basic punctuation for name
        if (isalpha(input[i]) || isdigit(input[i]) || input[i] == ' ' || input[i] == '.' || input[i] == '-') {
            cleaned[j++] = input[i];
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

int main() {
    char name[MAX_INPUT_LENGTH];
    char email[MAX_INPUT_LENGTH];
    char sanitizedName[MAX_INPUT_LENGTH];
    char sanitizedEmail[MAX_INPUT_LENGTH];

    printf("Welcome! Thank you for taking the time to provide your information.\n\n");

    // User Input: Name
    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // Remove trailing newline

    // Sanitize name input
    sanitize_input(name, sanitizedName);
    
    // User Input: Email
    printf("Now, please enter your email address: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = 0; // Remove trailing newline

    // Sanitize email input
    sanitize_input(email, sanitizedEmail);

    // Basic validation for sanitized input
    if (strlen(sanitizedName) == 0 || strlen(sanitizedEmail) == 0) {
        printf("It seems like your input didn't pass our sanitization checks. Please check and try again.\n");
        return 1; // Exit with an error code
    }

    // Display the sanitized results
    printf("\nThank you! Here are the sanitized details you provided:\n");
    printf("Sanitized Name: %s\n", sanitizedName);
    printf("Sanitized Email: %s\n", sanitizedEmail);
    printf("\nWe appreciate your cooperation and hope you have a wonderful day!\n");

    return 0; // Successful execution
}