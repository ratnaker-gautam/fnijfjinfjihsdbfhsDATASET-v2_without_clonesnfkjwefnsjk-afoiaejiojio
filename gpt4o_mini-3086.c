//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Define a constant for the maximum input length
#define MAX_LENGTH 1000

// Function to check if a character is alphanumeric
int is_alphanumeric(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9');
}

// Function to convert a character to lowercase
char to_lowercase(char ch) {
    return (ch >= 'A' && ch <= 'Z') ? ch + 'a' - 'A' : ch;
}

// Function to check if a given string is a palindrome
int is_palindrome(const char* str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Move left index forward if the character is not alphanumeric
        while (left < right && !is_alphanumeric(str[left])) {
            left++;
        }
        // Move right index backward if the character is not alphanumeric
        while (left < right && !is_alphanumeric(str[right])) {
            right--;
        }

        // Compare characters after converting to lowercase
        if (to_lowercase(str[left]) != to_lowercase(str[right])) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

int main() {
    char input[MAX_LENGTH];

    printf("Welcome to the Whimsical Palindrome Checker!\n");
    printf("Please enter a string (up to %d characters): ", MAX_LENGTH - 1);
    // Get user input
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character if present
        input[strcspn(input, "\n")] = '\0';

        // Check if the input is a palindrome
        if (is_palindrome(input)) {
            printf("Hooray! %s is a palindrome!\n", input);
        } else {
            printf("Alas! %s is not a palindrome.\n", input);
        }
    } else {
        printf("Oops! Something went wrong with the input.\n");
    }

    printf("Thank you for using the Whimsical Palindrome Checker!\n");
    return 0;
}