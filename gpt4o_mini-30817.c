//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000

// Function to clean the input string
void cleanString(const char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            cleaned[j++] = tolower(input[i]); // Convert to lowercase
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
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

// Main function - the heart of our palindrome checking adventure
int main() {
    char input[MAX_LEN];
    char cleaned[MAX_LEN];

    printf("Welcome to the Retro Palindrome Checker!\n");
    printf("Please enter a text: ");
    if (fgets(input, MAX_LEN, stdin) == NULL) {
        printf("Error reading input!\n");
        return 1;
    }

    // Remove newline character from input if it exists
    size_t inputLength = strlen(input);
    if (inputLength > 0 && input[inputLength - 1] == '\n') {
        input[inputLength - 1] = '\0';
    }

    // Clean the input string
    cleanString(input, cleaned);

    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The string \"%s\" is a palindrome!\n", input);
    } else {
        printf("The string \"%s\" is not a palindrome.\n", input);
    }

    // Add some retro flair
    printf("Thank you for using the Retro Palindrome Checker. Until next time!\n");

    return 0;
}