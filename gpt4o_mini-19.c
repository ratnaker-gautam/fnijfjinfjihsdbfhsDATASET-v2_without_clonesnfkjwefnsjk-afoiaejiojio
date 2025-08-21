//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to clean the input string by removing non-alphanumeric characters
void cleanString(const char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        // Check if character is alphanumeric
        if (isalnum((unsigned char)input[i])) {
            cleaned[j++] = tolower((unsigned char)input[i]); // Convert to lower case
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It's a palindrome
}

// Main function - the entry point of the program
int main() {
    char input[256]; // Input buffer for the user
    char cleaned[256]; // Cleaned buffer to store alphanumeric characters
    
    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string: ");
    
    // Getting user input
    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Error reading input!\n");
        return 1;
    }
    
    // Clean the input string
    cleanString(input, cleaned);
    
    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The string \"%s\" is a palindrome!\n", input);
    } else {
        printf("The string \"%s\" is not a palindrome.\n", input);
    }
    
    // Thank the user for their participation
    printf("Thank you for using the Palindrome Checker!\n");
    return 0;
}