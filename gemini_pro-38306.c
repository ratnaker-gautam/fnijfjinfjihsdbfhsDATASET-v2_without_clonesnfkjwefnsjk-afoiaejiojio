//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>  // for bool

#define MAX_STR_LEN 1024

// Function to check if a string is a palindrome
bool is_palindrome(const char *str) {
    // Check if the string is NULL or empty
    if (str == NULL || strlen(str) == 0) {
        return false;
    }

    // Get the length of the string
    size_t len = strlen(str);

    // Iterate over the string and compare each character to its corresponding character at the opposite end
    for (size_t i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return false;
        }
    }

    // If we reach the end of the string without finding any mismatched characters, the string is a palindrome
    return true;
}

// Main function
int main() {
    // Get the input string from the user
    char str[MAX_STR_LEN];
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Remove the newline character from the string
    str[strcspn(str, "\n")] = 0;

    // Check if the string is a palindrome
    bool is_palindrome_result = is_palindrome(str);

    // Print the result
    if (is_palindrome_result) {
        printf("%s is a palindrome.\n", str);
    } else {
        printf("%s is not a palindrome.\n", str);
    }

    return 0;
}