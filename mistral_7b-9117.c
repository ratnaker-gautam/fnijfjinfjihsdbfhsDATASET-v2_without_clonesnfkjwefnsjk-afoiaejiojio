//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 101

// Function to check if a character is alphanumeric
int is_alphanumeric(char c) {
    return (isalpha(c) || isdigit(c));
}

// Function to check if a string is palindrome
int is_palindrome(char str[]) {
    int start = 0;
    int end = strlen(str) - 1;

    // Loop while start and end indices are valid
    while (start <= end) {
        // If characters do not match, return false
        if (tolower(str[start]) != tolower(str[end])) {
            return 0;
        }

        // Increment start and decrement end indices
        start++;
        end--;
    }

    // If loop completes, string is palindrome
    return 1;
}

// Function to remove leading and trailing whitespaces
void remove_whitespaces(char str[]) {
    int i = 0, j = 0;

    // Loop while i is less than string length
    while (str[i] != '\0') {
        // If current character is not whitespace, copy it to new string
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }

        i++;
    }

    // Set null terminator at the end of new string
    str[j] = '\0';
}

int main() {
    char input[MAX_LENGTH];

    // Read input string from user
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove leading and trailing whitespaces
    remove_whitespaces(input);

    // Check if string is palindrome
    if (is_palindrome(input)) {
        printf("Palindrome\n");
    } else {
        printf("Not a palindrome\n");
    }

    return 0;
}