//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: mathematical
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_STRING_LENGTH 1000

int isPalindrome(char* str);
int isPalindromeRecursive(char* str, int start, int end);
int isPalindromeIterative(char* str);

int main() {
    char input[MAX_STRING_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_STRING_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    int result = isPalindrome(input);

    if (result == 1) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return 0;
}

int isPalindrome(char* str) {
    int result = isPalindromeIterative(str);
    if (result!= -1) {
        return result;
    }

    return isPalindromeRecursive(str, 0, strlen(str) - 1);
}

int isPalindromeRecursive(char* str, int start, int end) {
    if (start >= end) {
        return 1;
    }

    if (tolower(str[start])!= tolower(str[end])) {
        return 0;
    }

    return isPalindromeRecursive(str, start + 1, end - 1);
}

int isPalindromeIterative(char* str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (tolower(str[i])!= tolower(str[length - i - 1])) {
            return 0;
        }
    }

    return 1;
}