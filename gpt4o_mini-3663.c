//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void cleanInput(char* input, char* cleaned);
int isPalindrome(const char* str);

int main() {
    char input[256];
    char cleaned[256];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a phrase or a word: ");
    fgets(input, sizeof(input), stdin); // Read the input

    // Clean the input to ignore spaces and punctuation
    cleanInput(input, cleaned);

    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The input is a palindrome!\n");
    } else {
        printf("The input is not a palindrome.\n");
    }

    return 0;
}

/**
 * Cleans the input string by removing non-alphanumeric characters
 * and converting everything to lowercase.
 */
void cleanInput(char* input, char* cleaned) {
    int j = 0;  // Index for cleaned string
    for (int i = 0; i < strlen(input); i++) {
        if (isalnum((unsigned char)input[i])) { // Check for alphanumeric
            cleaned[j++] = tolower((unsigned char)input[i]); // Convert to lowercase
        }
    }
    cleaned[j] = '\0'; // Null terminate the cleaned string
}

/**
 * Checks if a string is a palindrome.
 * A palindrome reads the same backward as forward.
 */
int isPalindrome(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) { // Compare characters from both ends
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}