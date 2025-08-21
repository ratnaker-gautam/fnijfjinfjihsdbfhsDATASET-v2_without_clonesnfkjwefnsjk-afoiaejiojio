//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: future-proof
#include <stdio.h>
#include <stdbool.h>

// Define the maximum length of a string that can be checked for palindromicity.
#define MAX_STRING_LENGTH 1024

// Define the boolean return values for the palindrome checker function.
#define IS_PALINDROME true
#define IS_NOT_PALINDROME false

// Define a function to check if a string is a palindrome.
bool is_palindrome(const char *string) {
    // Get the length of the string.
    size_t length = strlen(string);

    // If the string is empty or has only one character, it is a palindrome.
    if (length <= 1) {
        return IS_PALINDROME;
    }

    // Define variables to keep track of the starting and ending indices of the string.
    size_t start = 0;
    size_t end = length - 1;

    // Compare the characters at the starting and ending indices.
    while (start < end) {
        if (string[start] != string[end]) {
            return IS_NOT_PALINDROME;
        }

        // Move the starting and ending indices towards each other.
        start++;
        end--;
    }

    // If the starting and ending indices have met, the string is a palindrome.
    return IS_PALINDROME;
}

// Define a function to test the palindrome checker function.
void test_palindrome_checker() {
    // Define a list of strings to test.
    const char *strings[] = {
        "",
        "a",
        "ab",
        "abc",
        "abcd",
        "abcba",
        "abcdcba",
        "12321",
        "racecar",
        "madamimadam"
    };

    // Define a list of expected results.
    bool expected_results[] = {
        IS_PALINDROME,
        IS_PALINDROME,
        IS_NOT_PALINDROME,
        IS_NOT_PALINDROME,
        IS_NOT_PALINDROME,
        IS_PALINDROME,
        IS_PALINDROME,
        IS_PALINDROME,
        IS_PALINDROME,
        IS_PALINDROME
    };

    // Test the palindrome checker function for each string.
    for (size_t i = 0; i < sizeof(strings) / sizeof(strings[0]); i++) {
        // Check if the string is a palindrome.
        bool result = is_palindrome(strings[i]);

        // Check if the result matches the expected result.
        if (result != expected_results[i]) {
            // Print an error message.
            printf("Error: The palindrome checker function returned an incorrect result for the string \"%s\".\n", strings[i]);
        }
    }
}

// Define the main function.
int main() {
    // Test the palindrome checker function.
    test_palindrome_checker();

    return 0;
}