//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to clean the input string
void cleanString(const char* input, char* cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a string is a palindrome
int isPalindrome(const char* str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It's a palindrome
}

int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Please enter a string (up to %d characters):\n", MAX_LENGTH - 1);
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Clean the input string
    cleanString(input, cleaned);

    // Output the cleaned string for debugging purposes
    printf("Cleaned string for palindrome check: %s\n", cleaned);

    // Check if cleaned string is a palindrome
    if (isPalindrome(cleaned)) {
        printf("The string is a palindrome!\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}