//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

// Function to strip non-alphanumeric characters and convert to lowercase
void sanitize_input(char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        if (isalnum((unsigned char)input[i])) {
            sanitized[j++] = tolower((unsigned char)input[i]);
        }
    }
    sanitized[j] = '\0'; // null-terminate the sanitized string
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // not a palindrome
        }
    }
    return 1; // is a palindrome
}

// Main function
int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized[MAX_INPUT_SIZE];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a string or number (up to %d characters):\n", MAX_INPUT_SIZE - 1);
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return 1; // exit in case of input error
    }

    // Sanitize the input
    sanitize_input(input, sanitized);

    // Check for palindrome
    if (is_palindrome(sanitized)) {
        printf("Yes, it's a palindrome!\n");
    } else {
        printf("No, it's not a palindrome.\n");
    }

    return 0;
}