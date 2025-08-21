//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to clean the input string and return the alphanumeric version
void cleanString(const char* input, char* cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum((unsigned char)input[i])) {
            cleaned[j++] = tolower((unsigned char)input[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Main function to run the palindrome checker
int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    // Prompt the user for input
    printf("Enter a string to check if it is a palindrome: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character that fgets captures
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }
        
        // Clean the input string
        cleanString(input, cleaned);

        // Check if the cleaned string is a palindrome
        if (isPalindrome(cleaned)) {
            printf("The string \"%s\" is a palindrome.\n", input);
        } else {
            printf("The string \"%s\" is not a palindrome.\n", input);
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}