//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: active
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to clean the input string by removing spaces and punctuation
void cleanString(const char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) { // Check if the character is alphanumeric
            cleaned[j++] = tolower(input[i]); // Convert to lowercase
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}

// Main function
int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];
    int shouldContinue = 1;

    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a string, and I will tell you if it's a palindrome.\n");

    while (shouldContinue) {
        printf("\nPlease enter a string (or type 'exit' to quit): ");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove the newline character from the input
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcmp(input, "exit") == 0) {
            shouldContinue = 0;
            printf("Exiting the Palindrome Checker. Goodbye!\n");
            continue;
        }

        // Clean the input string
        cleanString(input, cleaned);

        // Check for palindrome
        if (isPalindrome(cleaned)) {
            printf("The cleaned string \"%s\" is a palindrome!\n", cleaned);
        } else {
            printf("The cleaned string \"%s\" is NOT a palindrome.\n", cleaned);
        }
    }

    return 0;
}