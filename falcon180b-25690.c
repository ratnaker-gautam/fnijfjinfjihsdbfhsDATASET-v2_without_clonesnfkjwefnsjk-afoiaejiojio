//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LENGTH 1000

int isPalindrome(char* str);
int isPalindromeRecursive(char* str, int start, int end);
int isPalindromeIterative(char* str, int length);

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // remove newline character

    if (isPalindrome(input)) {
        printf("The input string is a palindrome.\n");
    } else {
        printf("The input string is not a palindrome.\n");
    }

    return 0;
}

int isPalindrome(char* str) {
    int length = strlen(str);
    if (length <= 1) {
        return 1; // single character or empty string is always a palindrome
    }

    return (isPalindromeRecursive(str, 0, length - 1) || isPalindromeIterative(str, length));
}

int isPalindromeRecursive(char* str, int start, int end) {
    if (start >= end) {
        return 1; // base case: single character or empty string is always a palindrome
    }

    if (tolower(str[start])!= tolower(str[end])) {
        return 0; // characters do not match, not a palindrome
    }

    return isPalindromeRecursive(str, start + 1, end - 1);
}

int isPalindromeIterative(char* str, int length) {
    for (int i = 0; i < length / 2; i++) {
        if (tolower(str[i])!= tolower(str[length - i - 1])) {
            return 0; // characters do not match, not a palindrome
        }
    }

    return 1; // all characters match, is a palindrome
}