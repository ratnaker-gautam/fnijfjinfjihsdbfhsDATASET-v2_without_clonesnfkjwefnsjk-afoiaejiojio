//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: authentic
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Check if a given string is palindrome via recursive calls.
bool is_palindrome_recursive(const char *str, int begin, int end) {
    // Base cases.
    if (begin >= end)
        return true;
    if (str[begin] != str[end])
        return false;

    // Check for other positions.
    return is_palindrome_recursive(str, begin + 1, end - 1);
}

// Check if a given string is palindrome using loop.
bool is_palindrome_iterative(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1])
            return false;
    }
    return true;
}

int main() {
    printf("Enter a string to check if it is palindrome (Press ENTER to exit):\n");

    char str[256];
    while (fgets(str, sizeof(str), stdin) != NULL) {
        // Remove the trailing newline character.
        str[strcspn(str, "\n")] = '\0';

        // Check if the string is empty.
        if (strlen(str) == 0) {
            printf("The string is empty. Please try again.\n");
            continue;
        }

        // Check if the string is palindrome using both recursive and iterative approaches.
        if (is_palindrome_recursive(str, 0, strlen(str) - 1)) {
            printf("Recursive: %s is a palindrome.\n", str);
        } else {
            printf("Recursive: %s is not a palindrome.\n", str);
        }

        if (is_palindrome_iterative(str)) {
            printf("Iterative: %s is a palindrome.\n", str);
        } else {
            printf("Iterative: %s is not a palindrome.\n", str);
        }
    }

    return 0;
}