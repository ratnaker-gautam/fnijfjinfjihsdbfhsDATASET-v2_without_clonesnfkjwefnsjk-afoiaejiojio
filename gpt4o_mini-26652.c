//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to validate if a character is alphanumeric
int is_alphanumeric(char character) {
    return (character >= 'A' && character <= 'Z') ||
           (character >= 'a' && character <= 'z') ||
           (character >= '0' && character <= '9');
}

// Function to normalize a string by making it lowercase
// and removing non-alphanumeric characters
void normalize_string(const char *input, char *normalized) {
    int index = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (is_alphanumeric(input[i])) {
            normalized[index++] = tolower(input[i]);
        }
    }
    normalized[index] = '\0'; // Null-terminate the string
}

// Function to check for palindrome
int is_palindrome(const char *normalized) {
    int length = strlen(normalized);
    for (int i = 0; i < length / 2; i++) {
        if (normalized[i] != normalized[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It's a palindrome
}

// Main function to handle user input and check for palindrome
int main() {
    char input[MAX_LENGTH];
    char normalized[MAX_LENGTH];

    // Prompt the user for input
    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a phrase (max %d characters): ", MAX_LENGTH - 1);
    
    // Read user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
        perror("Error reading input");
        return 1;
    }

    // Normalize the input string
    normalize_string(input, normalized);
    
    // Check for palindrome
    if (is_palindrome(normalized)) {
        printf("The phrase '%s' is a palindrome!\n", input);
    } else {
        printf("The phrase '%s' is not a palindrome.\n", input);
    }

    return 0;
}