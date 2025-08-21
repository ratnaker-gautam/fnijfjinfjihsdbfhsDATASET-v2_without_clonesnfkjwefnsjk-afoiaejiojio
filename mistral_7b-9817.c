//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Palindrome checker function
int is_palindrome(const char *str) {
    int start = 0;
    int end = strlen(str) - 1;

    // Loop until start index is less than or equal to end index
    while (start < end) {
        // If characters do not match, return false
        if (tolower(str[start]) != tolower(str[end])) {
            return 0;
        }
        // Move start index forward and end index backward
        start++;
        end--;
    }

    // If loop completes, all characters matched, return true
    return 1;
}

// Main function with test cases
int main() {
    char palindrome1[21] = "racecar";
    char palindrome2[13] = "evite";
    char palindrome3[11] = "level";
    char non_palindrome1[9] = "hello";
    char non_palindrome2[8] = "world";

    printf("Testing palindromes:\n");

    if (is_palindrome(palindrome1)) {
        printf("%s is a palindrome!\n", palindrome1);
    } else {
        printf("%s is NOT a palindrome!\n", palindrome1);
    }

    if (is_palindrome(palindrome2)) {
        printf("%s is a palindrome!\n", palindrome2);
    } else {
        printf("%s is NOT a palindrome!\n", palindrome2);
    }

    if (is_palindrome(palindrome3)) {
        printf("%s is a palindrome!\n", palindrome3);
    } else {
        printf("%s is NOT a palindrome!\n", palindrome3);
    }

    printf("\nTesting non-palindromes:\n");

    if (is_palindrome(non_palindrome1)) {
        printf("%s is a palindrome! (Whoops!)\n", non_palindrome1);
    } else {
        printf("%s is NOT a palindrome.\n", non_palindrome1);
    }

    if (is_palindrome(non_palindrome2)) {
        printf("%s is a palindrome! (No way!)\n", non_palindrome2);
    } else {
        printf("%s is NOT a palindrome.\n", non_palindrome2);
    }

    return 0;
}