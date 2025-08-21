//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    // Get the length of the string
    int len = strlen(str);

    // Check if the string is empty or has only one character
    if (len <= 1) {
        return 1;
    }

    // Create two pointers, one at the beginning and one at the end of the string
    const char *start = str;
    const char *end = str + len - 1;

    // Compare the characters at the two pointers
    while (start < end) {
        if (*start != *end) {
            return 0;
        }

        // Move the pointers towards each other
        start++;
        end--;
    }

    // If the pointers have met or crossed, the string is a palindrome
    return 1;
}

// Function to test the palindrome checker function
void test_palindrome_checker(const char *str) {
    // Check if the string is a palindrome
    int is_palindrome_result = is_palindrome(str);

    // Print the result
    printf("%s is %s palindrome.\n", str, is_palindrome_result ? "a" : "not a");
}

// Main function
int main() {
    // Test the palindrome checker function on a few different strings
    test_palindrome_checker("kayak");
    test_palindrome_checker("racecar");
    test_palindrome_checker("madam");
    test_palindrome_checker("hello");
    test_palindrome_checker("12321");

    return 0;
}