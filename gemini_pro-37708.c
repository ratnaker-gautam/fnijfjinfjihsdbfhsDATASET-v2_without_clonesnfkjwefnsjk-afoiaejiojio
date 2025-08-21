//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: rigorous
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a string is a palindrome
bool is_palindrome(const char *str) {
    // Check if the string is empty or NULL
    if (str == NULL || strlen(str) == 0) {
        return true;
    }

    // Iterate over the string from both ends
    int i = 0;
    int j = strlen(str) - 1;
    while (i < j) {
        // Check if the characters at the current indices are equal
        if (str[i] != str[j]) {
            return false;
        }

        // Move the indices closer to the center of the string
        i++;
        j--;
    }

    // If the loop finishes without finding any mismatched characters,
    // then the string is a palindrome
    return true;
}

// Function to test the palindrome checker function
void test_palindrome_checker() {
    // Test various strings to check if they are palindromes
    char *test_strings[] = {"hello", "racecar", "level", "madam", "kayak"};
    int num_tests = sizeof(test_strings) / sizeof(char *);

    for (int i = 0; i < num_tests; i++) {
        bool is_palindrome_result = is_palindrome(test_strings[i]);

        // Print the test string and the result
        printf("Test string: %s\n", test_strings[i]);
        printf("Is palindrome: %s\n\n", is_palindrome_result ? "true" : "false");
    }
}

int main() {
    // Test the palindrome checker function
    test_palindrome_checker();

    return 0;
}