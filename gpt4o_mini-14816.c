//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to clean the input string by removing non-alphanumeric characters and converting to lower case
void cleanString(const char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
bool isPalindrome(const char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return false;
        }
    }
    return true;
}

// Function to display the result
void displayResult(const char *original, const char *cleaned, bool result) {
    printf("Original Input: '%s'\n", original);
    printf("Cleaned Input: '%s'\n", cleaned);
    if (result) {
        printf("The input is a palindrome.\n");
    } else {
        printf("The input is not a palindrome.\n");
    }
}

// Main function
int main() {
    char input[256]; // Input buffer
    char cleaned[256]; // Buffer for the cleaned string

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (max 255 characters):\n");
    
    // Get input from user
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from the input if present
    input[strcspn(input, "\n")] = 0;

    // Clean the string
    cleanString(input, cleaned);
    
    // Check if the cleaned string is a palindrome
    bool result = isPalindrome(cleaned);
    
    // Display the result
    displayResult(input, cleaned, result);

    return 0;
}