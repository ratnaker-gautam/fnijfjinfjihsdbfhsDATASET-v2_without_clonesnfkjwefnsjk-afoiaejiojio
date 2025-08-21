//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function prototypes
void clearInputBuffer();
void getInputString(char *str, int size);
void preprocessString(char *input, char *cleaned);
int isPalindrome(const char *str);

// Main function that drives the program
int main() {
    char original[MAX_LENGTH];
    char cleaned[MAX_LENGTH];
    
    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a string (up to %d characters):\n", MAX_LENGTH - 1);
    
    getInputString(original, MAX_LENGTH);

    // Preprocess the input to remove unwanted characters
    preprocessString(original, cleaned);

    // Check if the cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The string is a palindrome! 🌟\n");
    } else {
        printf("The string is not a palindrome. 😢\n");
    }

    return 0;
}

// Function to clear the input buffer
void clearInputBuffer() {
    while (getchar() != '\n'); // discard all remaining characters in the input buffer
}

// Function to get a string safely from the user
void getInputString(char *str, int size) {
    if (fgets(str, size, stdin) != NULL) {
        str[strcspn(str, "\n")] = 0; // Remove newline character if present
    } else {
        clearInputBuffer(); // clear the buffer in case of reading error
    }
}

// Function to preprocess the input string
void preprocessString(char *input, char *cleaned) {
    int j = 0; // Index for cleaned string
    
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) { // Check if the character is alphanumeric
            cleaned[j++] = tolower(input[i]); // Convert to lowercase
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if the cleaned string is a palindrome
int isPalindrome(const char *str) {
    int length = strlen(str);
    
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}