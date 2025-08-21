//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: recursive
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LENGTH 1000

// Function to check if a character is a letter or digit
bool isValidChar(char c) {
    return (isalpha(c) || isdigit(c));
}

// Recursive function to check if a string is a palindrome
bool isPalindrome(char *str, int start, int end) {
    // Base case: string is empty or contains only one character
    if (start >= end) {
        return true;
    }

    // Check if first and last characters are equal
    if (!isValidChar(str[start]) ||!isValidChar(str[end])) {
        return false;
    }

    if (tolower(str[start])!= tolower(str[end])) {
        return false;
    }

    // Recursive case: check if the remaining substring is a palindrome
    return isPalindrome(str, start + 1, end - 1);
}

int main() {
    char input[MAX_LENGTH];

    // Prompt user for input
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Check if input is a palindrome
    if (isPalindrome(input, 0, strlen(input) - 1)) {
        printf("Input is a palindrome\n");
    } else {
        printf("Input is not a palindrome\n");
    }

    return 0;
}