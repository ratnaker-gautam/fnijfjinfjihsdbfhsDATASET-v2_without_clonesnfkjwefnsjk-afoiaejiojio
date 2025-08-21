//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to remove non-alphanumeric characters and convert to lower case
char *sanitize_input(const char *input) {
    int len = strlen(input);
    char *sanitized = (char *)malloc(len + 1);
    if (!sanitized) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    int j = 0;
    for (int i = 0; i < len; i++) {
        char c = input[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            sanitized[j++] = (c >= 'A' && c <= 'Z') ? c + 32 : c; // Convert to lower case
        }
    }
    sanitized[j] = '\0'; // Null-terminate the string
    return sanitized;
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Main function
int main() {
    char input[256];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a phrase (or word) to check if it is a palindrome:\n");

    // Read user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        return 1;
    }

    // Remove the newline character if present
    input[strcspn(input, "\n")] = '\0';

    // Sanitize the input
    char *cleaned_input = sanitize_input(input);

    // Check if the sanitized input is a palindrome
    if (is_palindrome(cleaned_input)) {
        printf("\"%s\" is a palindrome!\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    // Free allocated memory
    free(cleaned_input);

    printf("Thank you for using the Palindrome Checker!\n");
    return 0;
}