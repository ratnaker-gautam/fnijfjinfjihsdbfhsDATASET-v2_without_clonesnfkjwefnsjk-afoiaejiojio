//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to clean the input string
void cleanString(char *input, char *cleaned) {
    int j = 0;  // Index for cleaned string
    for (int i = 0; input[i] != '\0'; i++) {
        // Only add alphabetic characters and make them lowercase
        if (isalpha(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0';  // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0;  // Not a palindrome
        }
    }
    return 1;  // It is a palindrome
}

// Function to prompt for user input and check for palindromes
void checkPalindrome() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    while (1) {
        printf("Enter a string to check if it is a palindrome (or 'exit' to quit):\n");
        fgets(input, MAX_LENGTH, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        // Exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the palindrome checker. Goodbye!\n");
            break;
        }

        // Clean the input string
        cleanString(input, cleaned);
        
        // Check if the cleaned string is a palindrome
        if (isPalindrome(cleaned)) {
            printf("'%s' is a palindrome!\n", input);
        } else {
            printf("'%s' is not a palindrome.\n", input);
        }
    }
}

int main() {
    printf("Welcome to the Palindrome Checker!\n");
    checkPalindrome();
    return 0;
}