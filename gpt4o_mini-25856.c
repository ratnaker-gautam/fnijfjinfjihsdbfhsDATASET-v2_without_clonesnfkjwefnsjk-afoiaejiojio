//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: careful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to sanitize the input string
void sanitizeString(char *input, char *sanitized) {
    int j = 0;
    
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) { // Check for alphanumeric characters
            sanitized[j++] = tolower(input[i]); // Convert to lowercase
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Function to display result
void displayResult(int result, const char *original) {
    if (result) {
        printf("\"%s\" is a palindrome.\n", original);
    } else {
        printf("\"%s\" is not a palindrome.\n", original);
    }
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char sanitized[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter strings to check for palindromes. Type 'exit' to quit.\n");

    while (1) {
        printf("Enter a string: ");
        fgets(input, MAX_LENGTH, stdin);

        // Remove the newline character from fgets input
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Palindrome Checker. Goodbye!\n");
            break;
        }

        // Sanitize the input string
        sanitizeString(input, sanitized);
        
        // Check if the sanitized string is a palindrome
        int result = isPalindrome(sanitized);
        
        // Display the result
        displayResult(result, input);
    }

    return 0;
}