//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 100

void sanitize_input(char *input, char *sanitized) {
    int j = 0;

    for (int i = 0; input[i] != '\0' && j < MAX_INPUT - 1; i++) {
        // Remove leading/trailing whitespace
        if (isspace((unsigned char) input[i]) && j == 0) {
            continue;
        }
        // Allow only valid characters (letters, digits, and certain symbols)
        if (isalnum((unsigned char) input[i]) || input[i] == '.' || input[i] == '@' || input[i] == '_') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // null-terminate the sanitized string
}

int main() {
    char name[MAX_INPUT];
    char email[MAX_INPUT];
    char sanitized_name[MAX_INPUT];
    char sanitized_email[MAX_INPUT];

    printf("Enter your name: ");
    fgets(name, sizeof(name), stdin);
    // Remove newline character
    name[strcspn(name, "\n")] = 0;

    printf("Enter your email: ");
    fgets(email, sizeof(email), stdin);
    // Remove newline character
    email[strcspn(email, "\n")] = 0;

    // Sanitize the input
    sanitize_input(name, sanitized_name);
    sanitize_input(email, sanitized_email);

    // Display results
    printf("\nOriginal Name: %s\n", name);
    printf("Sanitized Name: %s\n", sanitized_name);
    printf("Original Email: %s\n", email);
    printf("Sanitized Email: %s\n", sanitized_email);

    // Check for empty sanitized input
    if (strlen(sanitized_name) == 0) {
        printf("No valid characters in name.\n");
    }
    if (strlen(sanitized_email) == 0) {
        printf("No valid characters in email.\n");
    }

    printf("\nProgram finished.\n");
    return 0;
}