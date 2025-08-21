//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to clean the input string by removing non-alphanumeric characters
// and converting to lowercase for uniform comparison.
void cleanString(const char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i]; i++) {
        // Check if the character is an alphanumeric character
        if (isalnum((unsigned char)input[i])) {
            cleaned[j++] = tolower((unsigned char)input[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome by comparing characters
// from both ends towards the middle.
int isPalindrome(const char *str) {
    int length = strlen(str);
    
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

int main() {
    char input[256];        // Array to store the user input
    char cleaned[256];      // Array to store the cleaned input
    int result;             // Variable to store the palindrome check result

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (max 255 characters):\n");
    
    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character if it exists
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        // Clean the input string
        cleanString(input, cleaned);
        printf("Cleaned input: '%s'\n", cleaned);
        
        // Check if the cleaned string is a palindrome
        result = isPalindrome(cleaned);
        if (result) {
            printf("The string is a palindrome!\n");
        } else {
            printf("The string is not a palindrome!\n");
        }
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}