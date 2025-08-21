//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to convert a character to lowercase and ignore non-alphanumeric characters
char to_lowercase_and_alpha(char ch) {
    if (isalnum(ch)) {
        return tolower(ch);
    }
    return '\0'; // Return null character if not alphanumeric
}

// Function to check if the input string is a palindrome
int is_palindrome(const char *str) {
    int left = 0, right = strlen(str) - 1;

    while (left < right) {
        // Skip non-alphanumeric characters from the left
        while (left < right && to_lowercase_and_alpha(str[left]) == '\0') {
            left++;
        }
        // Skip non-alphanumeric characters from the right
        while (left < right && to_lowercase_and_alpha(str[right]) == '\0') {
            right--;
        }

        // Check if the characters are equal
        if (to_lowercase_and_alpha(str[left]) != to_lowercase_and_alpha(str[right])) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    
    return 1; // Is a palindrome
}

// Function to get input from the user safely
void get_input(char *buffer, size_t size) {
    printf("Enter a string (max %lu characters): ", size - 1);
    fgets(buffer, size, stdin);

    // Remove newline character from the end if present
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

// Main function to execute the palindrome checker
int main() {
    char input[MAX_LENGTH];

    // Introductory message
    printf("Welcome to the Palindrome Checker!\n");
    printf("A palindrome is a word, phrase, number, or other sequence of characters that reads the same forward and backward (ignoring spaces, punctuation, and capitalization).\n\n");

    // Get user input
    get_input(input, sizeof(input));

    // Check if the input string is a palindrome
    if (is_palindrome(input)) {
        printf("\"%s\" is a palindrome!\n", input);
    } else {
        printf("\"%s\" is not a palindrome.\n", input);
    }

    return 0;
}