//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    // Get the length of the string
    size_t len = strlen(str);

    // Check if the string is empty or has only one character
    if (len == 0 || len == 1) {
        return 1;
    }

    // Check if the first and last characters are the same
    if (str[0] != str[len - 1]) {
        return 0;
    } else {
        // Recursively check if the remaining string is a palindrome
        return is_palindrome(str + 1);
    }
}

// Function to check if a number is a palindrome
int is_palindrome_number(int num) {
    // Convert the number to a string
    char str[100];
    sprintf(str, "%d", num);

    // Check if the number is a palindrome
    return is_palindrome(str);
}

// Function to test the palindrome checker functions
int main() {
    // Test with a few strings
    const char *strings[] = {"racecar", "level", "palindrome", "notpalindrome", "12321"};
    for (int i = 0; i < 5; i++) {
        if (is_palindrome(strings[i])) {
            printf("%s is a palindrome\n", strings[i]);
        } else {
            printf("%s is not a palindrome\n", strings[i]);
        }
    }

    // Test with a few numbers
    int numbers[] = {12321, 12345, 45454, 1234321, 987654321};
    for (int i = 0; i < 5; i++) {
        if (is_palindrome_number(numbers[i])) {
            printf("%d is a palindrome\n", numbers[i]);
        } else {
            printf("%d is not a palindrome\n", numbers[i]);
        }
    }

    return 0;
}