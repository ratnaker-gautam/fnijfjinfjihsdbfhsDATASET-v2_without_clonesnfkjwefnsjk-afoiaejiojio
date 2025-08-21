//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Function to check if a string is a palindrome
bool is_palindrome(const char *str) {
    // Check if the string is NULL or empty
    if (str == NULL || strlen(str) == 0) {
        return false;
    }

    // Get the length of the string
    size_t len = strlen(str);

    // Iterate over the string and compare the characters at the beginning and end
    for (size_t i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return false;
        }
    }

    // If the loop completes without finding any mismatched characters, the string is a palindrome
    return true;
}

// Function to test the palindrome checker
void test_palindrome_checker() {
    // Create an array of test strings
    const char *test_strings[] = {
        "racecar",
        "kayak",
        "level",
        "palindrome",
        "not a palindrome",
        "",
        NULL
    };

    // Iterate over the test strings and print whether each one is a palindrome or not
    for (size_t i = 0; test_strings[i] != NULL; i++) {
        printf("%s is %sa palindrome\n", test_strings[i], is_palindrome(test_strings[i]) ? "" : "not ");
    }
}

int main() {
    // Test the palindrome checker
    test_palindrome_checker();

    return 0;
}